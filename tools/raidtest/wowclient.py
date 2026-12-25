from __future__ import annotations

import ctypes
import ctypes.wintypes as wintypes
import hashlib
import json
import msvcrt
import os
import pathlib
import re
import subprocess
import sys
import threading
import time
from contextlib import contextmanager
from dataclasses import dataclass
from typing import Callable, Iterator

CLIENT_EXE = "wow_loot64.exe"
STATE = pathlib.Path(os.environ.get("LOCALAPPDATA", ".")) / "raid-pov"

SRP_N = int("894B645E89E1535BBDAD5B8B290650530801B18EBFBF5E8FAB3C82872A3E9BB7", 16)
SRP_G = 7

WINDOW_TIMEOUT_S = 90.0
LOGIN_SCREEN_WAITS_S = (15.0, 25.0, 40.0)
AUTH_TIMEOUT_S = 30.0
ENTER_WORLD_TRIES = 3
ENTER_WORLD_WAIT_S = 10.0
CLOSE_TIMEOUT_S = 30.0
LOGOUT_WAIT_S = 120.0
POLL_S = 1.0
CONFIG_POLL_S = 0.5
FOCUS_POLL_S = 0.1
HAND_OVER_TIMEOUT_S = 10.0
HAND_OVER_RETRY_S = 1.0

WM_CLOSE, WM_KEYDOWN, WM_KEYUP, WM_CHAR = 0x0010, 0x0100, 0x0101, 0x0102
VK_BACK, VK_RETURN = 0x08, 0x0D
SW_SHOWNOACTIVATE = 4
SWP_NOZORDER, SWP_NOACTIVATE = 0x0004, 0x0010
GW_HWNDNEXT, GW_OWNER = 2, 4
GWL_EXSTYLE, WS_EX_TOOLWINDOW = -20, 0x80
DWMWA_CLOAKED = 14
PM_NOREMOVE = 0
DPI_PER_MONITOR_V2 = -4
CLEAR_KEYS = 40

BOT_ADDONS = ("MultiBot", "CleanBot")

NAME = re.compile(r"[A-Za-z]{2,12}")
ACCOUNT = re.compile(r"[A-Za-z0-9_]{1,32}")


class ClientError(Exception):
    pass


class _Blob(ctypes.Structure):
    _fields_ = [("size", ctypes.c_ulong), ("data", ctypes.POINTER(ctypes.c_char))]


def _dpapi(protect: bool, data: bytes) -> bytes:
    crypt32, kernel32 = ctypes.windll.crypt32, ctypes.windll.kernel32
    call = crypt32.CryptProtectData if protect else crypt32.CryptUnprotectData
    call.argtypes = [ctypes.POINTER(_Blob), ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p,
                     ctypes.c_ulong, ctypes.POINTER(_Blob)]
    kernel32.LocalFree.argtypes = [ctypes.c_void_p]
    buffer = ctypes.create_string_buffer(data, len(data))
    source = _Blob(len(data), ctypes.cast(buffer, ctypes.POINTER(ctypes.c_char)))
    result = _Blob()
    ui_forbidden = 0x1
    if not call(ctypes.byref(source), None, None, None, None, ui_forbidden, ctypes.byref(result)):
        raise ClientError(f"Windows refused to {'encrypt' if protect else 'decrypt'} the camera password")
    try:
        return ctypes.string_at(result.data, result.size)
    finally:
        kernel32.LocalFree(result.data)


def credentials_file(account: str, state: pathlib.Path) -> pathlib.Path:
    return state / f"camera-{checked(account, ACCOUNT, 'account name').lower()}.dpapi"


def save_password(account: str, password: str, state: pathlib.Path = STATE) -> None:
    state.mkdir(parents=True, exist_ok=True)
    credentials_file(account, state).write_bytes(
        _dpapi(True, json.dumps({"account": account, "password": password}).encode("utf-8")))


def load_password(account: str, state: pathlib.Path = STATE) -> str | None:
    path = credentials_file(account, state)
    if not path.is_file():
        return None
    return json.loads(_dpapi(False, path.read_bytes()).decode("utf-8"))["password"]


def claim_client(camera: str, pid: int, state: pathlib.Path = STATE) -> None:
    folder = state / "clients"
    folder.mkdir(parents=True, exist_ok=True)
    (folder / f"{camera.lower()}.pid").write_text(str(pid), encoding="utf-8")


def release_client(camera: str, state: pathlib.Path = STATE) -> None:
    (state / "clients" / f"{camera.lower()}.pid").unlink(missing_ok=True)


def claimed_clients(state: pathlib.Path = STATE) -> dict[str, int]:
    found = {}
    for path in (state / "clients").glob("*.pid"):
        try:
            found[path.stem] = int(path.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
    return found


def windows_for(camera: str, windows: list[tuple[int, int]], claimed: dict[str, int]) -> list[tuple[int, int]]:
    own = [window for window in windows if window[1] == claimed.get(camera.lower())]
    taken = {pid for name, pid in claimed.items() if name != camera.lower()}
    return own or [window for window in windows if window[1] not in taken]


# all clients share one Config.wtf, read at start and rewritten at exit, so only one may start or close at a time
@contextmanager
def config_turn(state: pathlib.Path = STATE) -> Iterator[None]:
    state.mkdir(parents=True, exist_ok=True)
    with (state / "config.lock").open("a+b") as handle:
        while True:
            handle.seek(0)
            try:
                msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
                break
            except OSError:
                time.sleep(CONFIG_POLL_S)
        try:
            yield
        finally:
            handle.seek(0)
            msvcrt.locking(handle.fileno(), msvcrt.LK_UNLCK, 1)


def srp_verifier(account: str, password: str, salt: bytes) -> bytes:
    inner = hashlib.sha1(f"{account.upper()}:{password.upper()}".encode("utf-8")).digest()
    x = int.from_bytes(hashlib.sha1(salt + inner).digest(), "little")
    return pow(SRP_G, x, SRP_N).to_bytes(32, "little")


def query(sql: str, run=subprocess.run) -> list[list[str]]:
    done = run(["docker", "exec", "-i", "ac-database", "sh", "-c", 'mysql -uroot -p"$MYSQL_ROOT_PASSWORD" -N -B'],
               input=sql, capture_output=True, text=True)
    if done.returncode:
        raise ClientError(f"the database query failed: {done.stderr.strip()[-300:]}")
    return [line.split("\t") for line in done.stdout.splitlines() if line]


def checked(value: str, pattern: re.Pattern, what: str) -> str:
    if not pattern.fullmatch(value):
        raise ClientError(f"{value!r} is no {what}")
    return value


def character(name: str) -> str:
    checked(name, NAME, "character name")
    return name[0].upper() + name[1:].lower()


def camera_account(camera: str, run=subprocess.run) -> str:
    rows = query("SELECT a.username FROM acore_characters.characters c JOIN acore_auth.account a ON a.id = c.account "
                 f"WHERE c.name = '{character(camera)}'", run)
    if not rows:
        raise ClientError(f"no character named {camera}")
    return rows[0][0]


def character_index(camera: str, account: str, run=subprocess.run) -> int:
    rows = query("SELECT c.name FROM acore_characters.characters c JOIN acore_auth.account a ON a.id = c.account "
                 f"WHERE a.username = '{checked(account, ACCOUNT, 'account name')}' ORDER BY c.guid", run)
    names = [row[0].lower() for row in rows]
    if camera.lower() not in names:
        raise ClientError(f"{camera} is not on account {account}")
    return names.index(camera.lower())


def password_matches(account: str, password: str, run=subprocess.run) -> bool:
    rows = query("SELECT HEX(salt), HEX(verifier) FROM acore_auth.account "
                 f"WHERE username = '{checked(account, ACCOUNT, 'account name')}'", run)
    if not rows:
        raise ClientError(f"no account named {account}")
    salt, verifier = (bytes.fromhex(value) for value in rows[0])
    return srp_verifier(account, password, salt) == verifier


def last_login(account: str, run=subprocess.run) -> str:
    rows = query(f"SELECT last_login FROM acore_auth.account WHERE username = '{checked(account, ACCOUNT, 'account name')}'",
                 run)
    return rows[0][0] if rows else ""


def online(camera: str, run=subprocess.run) -> bool:
    rows = query(f"SELECT online FROM acore_characters.characters WHERE name = '{character(camera)}'", run)
    return bool(rows) and rows[0][0] == "1"


def config_text(text: str, values: dict[str, str]) -> str:
    newline = "\r\n" if "\r\n" in text else "\n"
    lines = text.splitlines()
    missing = dict(values)
    for i, line in enumerate(lines):
        found = re.match(r'SET (\S+) "', line)
        if found and found.group(1) in missing:
            name = found.group(1)
            lines[i] = f'SET {name} "{missing.pop(name)}"'
    lines += [f'SET {name} "{value}"' for name, value in missing.items()]
    return newline.join(lines) + newline


def saved_view(client: pathlib.Path, account: str, slot: int) -> tuple[float, float, float] | None:
    path = client / "WTF" / "Account" / checked(account, ACCOUNT, "account name").upper() / "config-cache.wtf"
    try:
        values = dict(re.findall(r'^SET (\S+) "([^"]*)"', path.read_bytes().decode("latin-1"), re.M))
    except OSError:
        return None
    letter = "ABCDE"[slot - 1]
    try:
        return (float(values[f"cameraDistance{letter}"]), float(values[f"cameraPitch{letter}"]),
                float(values.get(f"cameraYaw{letter}", 0.0)))
    except (KeyError, ValueError):
        return None


def write_config(client: pathlib.Path, values: dict[str, str]) -> None:
    path = client / "WTF" / "Config.wtf"
    old = path.read_bytes().decode("latin-1") if path.is_file() else ""
    path.write_bytes(config_text(old, values).encode("latin-1"))


def without_addons(text: str, names: tuple[str, ...]) -> str:
    newline = "\r\n" if "\r\n" in text else "\n"
    kept = [line for line in text.splitlines() if line.partition(":")[0].strip() not in names]
    return newline.join(kept + [f"{name}: disabled" for name in names]) + newline


def turn_off_addons(client: pathlib.Path, account: str, camera: str, names: tuple[str, ...] = BOT_ADDONS) -> None:
    folder = client / "WTF" / "Account" / checked(account, ACCOUNT, "account name").upper()
    for path in folder.glob(f"*/{character(camera)}/AddOns.txt"):
        old = path.read_bytes().decode("latin-1")
        new = without_addons(old, names)
        if new != old:
            path.write_bytes(new.encode("latin-1"))


def is_client(image: str, client: pathlib.Path) -> bool:
    wanted = os.path.normcase(os.path.abspath(client))
    image = os.path.normcase(os.path.abspath(image))
    return wanted in (image, os.path.dirname(image))


def client_windows(client: pathlib.Path) -> list[tuple[int, int]]:
    user32, kernel32 = ctypes.windll.user32, ctypes.windll.kernel32
    user32.IsWindowVisible.argtypes = [ctypes.c_void_p]
    user32.GetWindow.argtypes = [ctypes.c_void_p, ctypes.c_uint]
    user32.GetWindow.restype = ctypes.c_void_p
    user32.GetWindowThreadProcessId.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_ulong)]
    kernel32.OpenProcess.restype = ctypes.c_void_p
    kernel32.QueryFullProcessImageNameW.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_wchar_p,
                                                    ctypes.POINTER(ctypes.c_ulong)]
    kernel32.CloseHandle.argtypes = [ctypes.c_void_p]

    found: list[tuple[int, int]] = []

    def visit(hwnd, _):
        if not hwnd or not user32.IsWindowVisible(hwnd) or user32.GetWindow(hwnd, 4):
            return True
        pid = ctypes.c_ulong()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
        process = kernel32.OpenProcess(0x1000, False, pid.value)
        if not process:
            return True
        try:
            size = ctypes.c_ulong(1024)
            name = ctypes.create_unicode_buffer(1024)
            if kernel32.QueryFullProcessImageNameW(process, 0, name, ctypes.byref(size)) and \
                    is_client(name.value, client):
                found.append((hwnd, pid.value))
        finally:
            kernel32.CloseHandle(process)
        return True

    callback = ctypes.WINFUNCTYPE(ctypes.c_bool, ctypes.c_void_p, ctypes.c_void_p)(visit)
    user32.EnumWindows(callback, 0)
    return found


def unminimize(hwnd: int) -> None:
    user32 = ctypes.windll.user32
    user32.IsIconic.argtypes = [ctypes.c_void_p]
    user32.ShowWindow.argtypes = [ctypes.c_void_p, ctypes.c_int]
    if user32.IsIconic(hwnd):
        user32.ShowWindow(hwnd, SW_SHOWNOACTIVATE)


def _post(hwnd: int, message: int, wparam: int, lparam: int) -> None:
    user32 = ctypes.windll.user32
    user32.PostMessageW.argtypes = [ctypes.c_void_p, ctypes.c_uint, ctypes.c_size_t, ctypes.c_ssize_t]
    if not user32.PostMessageW(hwnd, message, wparam, lparam):
        raise ClientError("the WoW window took no message")


# PostMessage only, SendInput would type the password into whatever window is in front (retail WoW too)
def post_key(hwnd: int, vk: int) -> None:
    scan = ctypes.windll.user32.MapVirtualKeyW(vk, 0)
    _post(hwnd, WM_KEYDOWN, vk, 1 | (scan << 16))
    _post(hwnd, WM_KEYUP, vk, 1 | (scan << 16) | (1 << 30) | (1 << 31))


def post_text(hwnd: int, text: str) -> None:
    for char in text:
        _post(hwnd, WM_CHAR, ord(char), 1)


def _physical_pixels(call: Callable):
    user32 = ctypes.windll.user32
    user32.SetThreadDpiAwarenessContext.argtypes = [ctypes.c_void_p]
    user32.SetThreadDpiAwarenessContext.restype = ctypes.c_void_p
    old = user32.SetThreadDpiAwarenessContext(DPI_PER_MONITOR_V2)
    try:
        return call(user32)
    finally:
        user32.SetThreadDpiAwarenessContext(old)


def place_window(hwnd: int, rect: tuple[int, int, int, int]) -> None:
    def run(user32):
        user32.SetWindowPos.argtypes = [ctypes.c_void_p, ctypes.c_void_p] + [ctypes.c_int] * 4 + [ctypes.c_uint]
        user32.SetWindowPos(hwnd, None, *rect, SWP_NOZORDER | SWP_NOACTIVATE)
    _physical_pixels(run)


# don't let the window cover the whole monitor, gfxcapture then only ever gets its first frame
def fit_window(hwnd: int, size: tuple[int, int]) -> tuple[int, int, int, int]:
    def run(user32):
        user32.GetWindowRect.argtypes = [ctypes.c_void_p, ctypes.POINTER(wintypes.RECT)]
        rect = wintypes.RECT()
        user32.GetWindowRect(hwnd, ctypes.byref(rect))
        return rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top
    old = _physical_pixels(run)
    place_window(hwnd, (old[0], old[1], *size))
    return old


def _owner(hwnd: int) -> tuple[int, int]:
    user32 = ctypes.windll.user32
    user32.GetWindowThreadProcessId.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_ulong)]
    pid = ctypes.c_ulong()
    thread = user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
    return thread, pid.value


def takes_focus(hwnd: int, cameras: set[int]) -> bool:
    user32, dwm = ctypes.windll.user32, ctypes.windll.dwmapi
    for name in ("IsWindow", "IsWindowVisible", "IsIconic", "GetWindowTextLengthW"):
        getattr(user32, name).argtypes = [ctypes.c_void_p]
    user32.GetWindow.argtypes = [ctypes.c_void_p, ctypes.c_uint]
    user32.GetWindow.restype = ctypes.c_void_p
    user32.GetWindowLongW.argtypes = [ctypes.c_void_p, ctypes.c_int]
    dwm.DwmGetWindowAttribute.argtypes = [ctypes.c_void_p, ctypes.c_uint, ctypes.c_void_p, ctypes.c_uint]
    if not hwnd or not user32.IsWindow(hwnd) or _owner(hwnd)[1] in cameras:
        return False
    cloaked = ctypes.c_uint()
    dwm.DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, ctypes.byref(cloaked), ctypes.sizeof(cloaked))
    return bool(user32.IsWindowVisible(hwnd) and not user32.IsIconic(hwnd) and not cloaked.value
                and not user32.GetWindow(hwnd, GW_OWNER) and user32.GetWindowTextLengthW(hwnd)
                and not user32.GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)


def window_below(hwnd: int, cameras: set[int]) -> int:
    user32 = ctypes.windll.user32
    user32.GetWindow.argtypes = [ctypes.c_void_p, ctypes.c_uint]
    user32.GetWindow.restype = ctypes.c_void_p
    below = user32.GetWindow(hwnd, GW_HWNDNEXT)
    while below and not takes_focus(below, cameras):
        below = user32.GetWindow(below, GW_HWNDNEXT)
    return below or 0


def hand_over(front: int, target: int) -> bool:
    user32, kernel32 = ctypes.windll.user32, ctypes.windll.kernel32
    user32.SetForegroundWindow.argtypes = [ctypes.c_void_p]
    ours, theirs = kernel32.GetCurrentThreadId(), _owner(front)[0]
    user32.AttachThreadInput(ours, theirs, True)
    try:
        return bool(user32.SetForegroundWindow(target))
    finally:
        user32.AttachThreadInput(ours, theirs, False)


class FocusGuard:
    def __init__(self, pid: int, previous: int):
        self.pid = pid
        self.previous = previous
        self.stopped = threading.Event()
        self.thread = threading.Thread(target=self._run, daemon=True)
        self.thread.start()

    @staticmethod
    def foreground() -> int:
        ctypes.windll.user32.GetForegroundWindow.restype = ctypes.c_void_p
        return ctypes.windll.user32.GetForegroundWindow() or 0

    # leave the other camera's client out, or the two guards keep passing the focus back and forth
    def cameras(self) -> set[int]:
        return {self.pid, *claimed_clients().values()}

    def give_back(self, front: int) -> None:
        cameras = self.cameras()
        target = self.previous if takes_focus(self.previous, cameras) else window_below(front, cameras)
        if not target or hand_over(front, target):
            return
        # windows can keep refusing SetForegroundWindow in this process, a freshly started one gets through
        try:
            subprocess.run([sys.executable, "-I", __file__, str(front), str(target)],
                           creationflags=subprocess.CREATE_NO_WINDOW, timeout=HAND_OVER_TIMEOUT_S, check=False)
        except subprocess.TimeoutExpired:
            pass
        self.stopped.wait(HAND_OVER_RETRY_S)

    def _run(self) -> None:
        # AttachThreadInput fails for a thread with no message queue, and peeking is what creates one
        ctypes.windll.user32.PeekMessageW(ctypes.byref(wintypes.MSG()), None, 0, 0, PM_NOREMOVE)
        while not self.stopped.wait(FOCUS_POLL_S):
            front = self.foreground()
            if not front or front == self.previous:
                continue
            pid = _owner(front)[1]
            if pid == self.pid:
                self.give_back(front)
            elif pid not in self.cameras():
                self.previous = front

    def stop(self) -> None:
        self.stopped.set()
        self.thread.join(1.0)


@dataclass
class Session:
    camera: str
    hwnd: int
    process: subprocess.Popen | None = None
    guard: FocusGuard | None = None
    restore: tuple[int, int, int, int] | None = None


class Keys:
    def __init__(self, hwnd: int):
        self.hwnd = hwnd

    def enter(self) -> None:
        post_key(self.hwnd, VK_RETURN)

    def password(self, password: str) -> None:
        for _ in range(CLEAR_KEYS):
            post_key(self.hwnd, VK_BACK)
        post_text(self.hwnd, password)


def wait_for(check: Callable[[], bool], timeout_s: float, clock: Callable[[], float], sleep: Callable[[float], None]) \
        -> bool:
    deadline = clock() + timeout_s
    while True:
        if check():
            return True
        if clock() >= deadline:
            return False
        sleep(POLL_S)


def log_in(keys, password: str, authed: Callable[[], bool], in_world: Callable[[], bool],
           clock: Callable[[], float] = time.monotonic, sleep: Callable[[float], None] = time.sleep) -> str:
    keys.password(password)
    keys.enter()
    if not wait_for(authed, AUTH_TIMEOUT_S, clock, sleep):
        return "the login screen took no password"
    for _ in range(ENTER_WORLD_TRIES):
        sleep(ENTER_WORLD_WAIT_S / 2)
        keys.enter()
        if wait_for(in_world, ENTER_WORLD_WAIT_S, clock, sleep):
            return ""
    return "character select never entered the world"


def launch(client: pathlib.Path, core: pathlib.Path | None = None) -> subprocess.Popen:
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = SW_SHOWNOACTIVATE
    process = subprocess.Popen([str(client / CLIENT_EXE)], cwd=client, startupinfo=info)
    watcher = core / "apps" / "client-crash" / "watch-freezes.ps1" if core else None
    if watcher and watcher.is_file():
        subprocess.Popen(["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", str(watcher),
                          "-ProcessId", str(process.pid)], creationflags=subprocess.CREATE_NO_WINDOW,
                         stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return process


def window_of(process: subprocess.Popen, client: pathlib.Path, timeout_s: float = WINDOW_TIMEOUT_S) -> int:
    deadline = time.monotonic() + timeout_s
    while time.monotonic() < deadline:
        if process.poll() is not None:
            raise ClientError(f"the client exited at start with code {process.returncode}")
        for hwnd, pid in client_windows(client):
            if pid == process.pid:
                return hwnd
        time.sleep(POLL_S)
    raise ClientError(f"the client opened no window in {timeout_s:.0f} s")


def end_client(session: Session) -> None:
    if session.process is not None and session.process.poll() is None:
        try:
            _post(session.hwnd, WM_CLOSE, 0, 0)
        except ClientError:
            pass
        try:
            session.process.wait(CLOSE_TIMEOUT_S)
        except subprocess.TimeoutExpired:
            session.process.kill()
            session.process.wait(CLOSE_TIMEOUT_S)
    if session.guard:
        session.guard.stop()
    release_client(session.camera)


def close(session: Session) -> None:
    if session.restore:
        place_window(session.hwnd, session.restore)
    with config_turn():
        end_client(session)


def start_client(camera: str, client: pathlib.Path, core: pathlib.Path | None, size: tuple[int, int],
                 config: dict[str, str]) -> Session:
    with config_turn():
        previous = FocusGuard.foreground()
        write_config(client, config)
        process = launch(client, core)
        claim_client(camera, process.pid)
        session = Session(camera, 0, process, FocusGuard(process.pid, previous))
        try:
            session.hwnd = window_of(process, client)
            fit_window(session.hwnd, size)
        except BaseException:
            end_client(session)
            raise
    return session


def bring_up(camera: str, client: pathlib.Path, size: tuple[int, int], core: pathlib.Path | None = None,
             log: Callable[[str], None] = print) -> Session:
    def windows() -> list[tuple[int, int]]:
        return windows_for(camera, client_windows(client), claimed_clients())

    if online(camera) and not windows():
        log(f"camera: {camera} is still in the world with no client open, waiting for the logout")
        wait_for(lambda: not online(camera), LOGOUT_WAIT_S, time.monotonic, time.sleep)
    if online(camera):
        found = windows()
        if len(found) != 1:
            raise ClientError(f"{camera} is online but {len(found)} 3.3.5 clients could be its own: "
                              "leave only the camera's open")
        hwnd, pid = found[0]
        claim_client(camera, pid)
        unminimize(hwnd)
        return Session(camera, hwnd, restore=fit_window(hwnd, size))

    account = camera_account(camera)
    password = load_password(account)
    if password is None:
        raise ClientError(f"no password is stored for {account}: run `pov.py camera-setup --camera {camera}` once")
    index = character_index(camera, account)
    turn_off_addons(client, account, camera)

    problems = []
    for wait_s in LOGIN_SCREEN_WAITS_S:
        session = start_client(camera, client, core, size,
                               {"accountName": account.upper(), "lastCharacterIndex": str(index)})
        log(f"camera: client started (pid {session.process.pid}), logging {camera} in")
        try:
            time.sleep(wait_s)
            before = last_login(account)
            problem = log_in(Keys(session.hwnd), password, lambda: last_login(account) != before,
                             lambda: online(camera))
        except BaseException:
            close(session)
            raise
        if not problem:
            log(f"camera: {camera} is in the world")
            return session
        problems.append(problem)
        log(f"camera: {problem}, restarting the client")
        close(session)
    raise ClientError(f"{camera} could not log in: {'; '.join(problems)}")


if __name__ == "__main__":
    hand_over(int(sys.argv[1]), int(sys.argv[2]))
