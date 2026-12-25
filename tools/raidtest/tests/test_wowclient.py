from __future__ import annotations

import pathlib
import subprocess
import sys
import tempfile
import threading
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import wowclient  # noqa: E402


class ClientWindow(unittest.TestCase):
    CLIENT = pathlib.Path(r"A:\WOW\world of warcraft 3.3.5a hd")

    def test_any_exe_in_the_client_folder_counts(self):
        self.assertTrue(wowclient.is_client(r"A:\WOW\World of Warcraft 3.3.5a HD\wow_loot64.exe", self.CLIENT))

    def test_retail_in_another_folder_does_not(self):
        self.assertFalse(wowclient.is_client(r"A:\WOW\World of Warcraft\_forever_\Wow.exe", self.CLIENT))

    def test_a_named_exe_matches_only_itself(self):
        exe = self.CLIENT / "wow_loot64.exe"
        self.assertTrue(wowclient.is_client(r"A:\WOW\world of warcraft 3.3.5a hd\wow_loot64.exe", exe))
        self.assertFalse(wowclient.is_client(r"A:\WOW\world of warcraft 3.3.5a hd\wow.exe", exe))


class SrpVerifier(unittest.TestCase):
    SALT = bytes.fromhex("4D7050568A1F0417C037766F34ADEF3F2ADDA380F458C74C77D54B67F97A79E6")
    VERIFIER = bytes.fromhex("D01A19852B88245F1C2F2D50D85E20DEAD34C062A869878342B5FE7B8F6BD557")

    def test_it_matches_what_the_server_stored(self):
        self.assertEqual(wowclient.srp_verifier("POVSRPTEST", "Camera123", self.SALT), self.VERIFIER)

    def test_case_does_not_matter_like_in_the_client(self):
        self.assertEqual(wowclient.srp_verifier("povsrptest", "CAMERA123", self.SALT), self.VERIFIER)

    def test_another_password_does_not_match(self):
        self.assertNotEqual(wowclient.srp_verifier("POVSRPTEST", "Camera124", self.SALT), self.VERIFIER)


class ConfigText(unittest.TestCase):
    def test_a_set_line_is_replaced_and_a_missing_one_added(self):
        old = 'SET realmName "AzerothCore"\nSET lastCharacterIndex "0"\n'
        new = wowclient.config_text(old, {"lastCharacterIndex": "3", "accountName": "ADMIN"})
        self.assertEqual(new, 'SET realmName "AzerothCore"\nSET lastCharacterIndex "3"\nSET accountName "ADMIN"\n')

    def test_crlf_files_keep_crlf(self):
        new = wowclient.config_text('SET a "1"\r\nSET b "2"\r\n', {"b": "3"})
        self.assertEqual(new, 'SET a "1"\r\nSET b "3"\r\n')

    def test_a_name_that_only_starts_the_same_is_left_alone(self):
        new = wowclient.config_text('SET accountNameX "x"\n', {"accountName": "ADMIN"})
        self.assertEqual(new, 'SET accountNameX "x"\nSET accountName "ADMIN"\n')


class BotAddons(unittest.TestCase):
    def test_a_listed_addon_is_turned_off_and_an_unlisted_one_added(self):
        new = wowclient.without_addons("ElvUI: enabled\r\nMultiBot: enabled\r\n", ("MultiBot", "CleanBot"))
        self.assertEqual(new, "ElvUI: enabled\r\nMultiBot: disabled\r\nCleanBot: disabled\r\n")

    def test_doing_it_twice_changes_nothing(self):
        once = wowclient.without_addons("MultiBotX: enabled\n", ("MultiBot",))
        self.assertEqual(once, "MultiBotX: enabled\nMultiBot: disabled\n")
        self.assertEqual(wowclient.without_addons(once, ("MultiBot",)), once)

    def test_only_the_camera_character_loses_them(self):
        with tempfile.TemporaryDirectory() as folder:
            client = pathlib.Path(folder)
            realm = client / "WTF" / "Account" / "ADMIN" / "AzerothCore"
            for name in ("Filmer", "Player"):
                (realm / name).mkdir(parents=True)
                (realm / name / "AddOns.txt").write_bytes(b"ElvUI: enabled\r\n")
            wowclient.turn_off_addons(client, "admin", "Filmer", ("MultiBot",))
            self.assertEqual((realm / "Filmer" / "AddOns.txt").read_bytes(),
                             b"ElvUI: enabled\r\nMultiBot: disabled\r\n")
            self.assertEqual((realm / "Player" / "AddOns.txt").read_bytes(), b"ElvUI: enabled\r\n")


class SavedView(unittest.TestCase):
    def test_a_saved_view_is_read_from_the_account_cache(self):
        with tempfile.TemporaryDirectory() as folder:
            client = pathlib.Path(folder)
            cache = client / "WTF" / "Account" / "ADMIN" / "config-cache.wtf"
            cache.parent.mkdir(parents=True)
            cache.write_bytes(b'SET cameraDistanceC "12.0"\r\nSET cameraDistanceD "15.000000"\r\n'
                              b'SET cameraPitchD "88.400004"\r\nSET cameraYawD "359.550014"\r\n')
            self.assertEqual(wowclient.saved_view(client, "admin", 4), (15.0, 88.400004, 359.550014))
            self.assertIsNone(wowclient.saved_view(client, "admin", 3))
            self.assertIsNone(wowclient.saved_view(client, "other", 4))


class Names(unittest.TestCase):
    def test_sql_never_sees_a_bad_name(self):
        with self.assertRaises(wowclient.ClientError):
            wowclient.online("Bob' OR '1'='1")
        with self.assertRaises(wowclient.ClientError):
            wowclient.last_login("ADMIN; DROP TABLE account")

    def test_a_character_name_is_spelled_the_way_the_game_stores_it(self):
        self.assertEqual(wowclient.character("raidRECORDER"), "Raidrecorder")


class FakeKeys:
    def __init__(self):
        self.pressed: list[str] = []

    def enter(self):
        self.pressed.append("enter")

    def password(self, password):
        self.pressed.append(f"password {password}")


class Clock:
    def __init__(self):
        self.now = 0.0

    def __call__(self):
        return self.now

    def sleep(self, seconds):
        self.now += seconds


class LogIn(unittest.TestCase):
    def test_password_then_enter_then_enter_world(self):
        keys, clock = FakeKeys(), Clock()
        problem = wowclient.log_in(keys, "pw", lambda: clock.now >= 3, lambda: clock.now >= 12, clock, clock.sleep)
        self.assertEqual(problem, "")
        self.assertEqual(keys.pressed, ["password pw", "enter", "enter"])

    def test_no_login_means_the_screen_took_no_password(self):
        keys, clock = FakeKeys(), Clock()
        problem = wowclient.log_in(keys, "pw", lambda: False, lambda: False, clock, clock.sleep)
        self.assertIn("took no password", problem)
        self.assertEqual(keys.pressed, ["password pw", "enter"])

    def test_character_select_gets_a_few_enters_then_gives_up(self):
        keys, clock = FakeKeys(), Clock()
        problem = wowclient.log_in(keys, "pw", lambda: True, lambda: False, clock, clock.sleep)
        self.assertIn("never entered the world", problem)
        self.assertEqual(keys.pressed, ["password pw", "enter"] + ["enter"] * wowclient.ENTER_WORLD_TRIES)


@unittest.skipUnless(sys.platform == "win32", "DPAPI is Windows only")
class Credentials(unittest.TestCase):
    def test_the_stored_password_reads_back_and_is_not_plain_text(self):
        with tempfile.TemporaryDirectory() as folder:
            state = pathlib.Path(folder)
            wowclient.save_password("ADMIN", "s3cret-pw", state)
            self.assertNotIn(b"s3cret-pw", (state / "camera-admin.dpapi").read_bytes())
            self.assertEqual(wowclient.load_password("ADMIN", state), "s3cret-pw")

    def test_each_account_keeps_its_own(self):
        with tempfile.TemporaryDirectory() as folder:
            state = pathlib.Path(folder)
            wowclient.save_password("ADMIN", "one", state)
            wowclient.save_password("ADMIN1", "two", state)
            self.assertEqual([wowclient.load_password(name, state) for name in ("admin", "admin1")], ["one", "two"])

    def test_nothing_stored_reads_as_none(self):
        with tempfile.TemporaryDirectory() as folder:
            self.assertIsNone(wowclient.load_password("ADMIN", pathlib.Path(folder)))


class ClientOwners(unittest.TestCase):
    WINDOWS = [(11, 101), (12, 102)]

    def test_a_camera_gets_the_window_it_claimed(self):
        self.assertEqual(wowclient.windows_for("Raidcamera", self.WINDOWS, {"raidrecorder": 101, "raidcamera": 102}),
                         [(12, 102)])

    def test_another_cameras_window_is_never_its_own(self):
        self.assertEqual(wowclient.windows_for("Raidcamera", self.WINDOWS[:1], {"raidrecorder": 101}), [])

    def test_a_client_nobody_claimed_may_be_the_cameras(self):
        self.assertEqual(wowclient.windows_for("Raidcamera", self.WINDOWS, {"raidrecorder": 101}), [(12, 102)])

    def test_a_claim_left_by_a_closed_client_is_ignored(self):
        self.assertEqual(wowclient.windows_for("Raidcamera", self.WINDOWS[:1], {"raidcamera": 999}), [(11, 101)])

    def test_claims_are_written_read_and_released(self):
        with tempfile.TemporaryDirectory() as folder:
            state = pathlib.Path(folder)
            self.assertEqual(wowclient.claimed_clients(state), {})
            wowclient.claim_client("Raidrecorder", 101, state)
            wowclient.claim_client("Raidcamera", 102, state)
            (state / "clients" / "broken.pid").write_text("", encoding="utf-8")
            self.assertEqual(wowclient.claimed_clients(state), {"raidrecorder": 101, "raidcamera": 102})
            wowclient.release_client("Raidrecorder", state)
            wowclient.release_client("Raidrecorder", state)
            self.assertEqual(wowclient.claimed_clients(state), {"raidcamera": 102})


@unittest.skipUnless(sys.platform == "win32", "file locking is Windows only")
class ConfigTurn(unittest.TestCase):
    def test_a_second_recorder_waits_for_the_first(self):
        with tempfile.TemporaryDirectory() as folder, mock.patch.object(wowclient, "CONFIG_POLL_S", 0.01):
            state, order, inside = pathlib.Path(folder), [], threading.Event()

            def second():
                inside.wait(5)
                with wowclient.config_turn(state):
                    order.append("second")

            thread = threading.Thread(target=second)
            thread.start()
            with wowclient.config_turn(state):
                inside.set()
                thread.join(0.2)
                order.append("first")
            thread.join(5)
            self.assertEqual(order, ["first", "second"])

    def test_a_recorder_that_died_holds_nobody_up(self):
        with tempfile.TemporaryDirectory() as folder:
            script = (f"import os, pathlib, sys; sys.path.insert(0, {str(pathlib.Path(wowclient.__file__).parent)!r}); "
                      f"import wowclient; wowclient.config_turn(pathlib.Path({folder!r})).__enter__(); os._exit(0)")
            subprocess.run([sys.executable, "-c", script], check=True, timeout=30)
            with wowclient.config_turn(pathlib.Path(folder)):
                pass


class Focus(unittest.TestCase):
    def guard(self, previous: int) -> wowclient.FocusGuard:
        guard = object.__new__(wowclient.FocusGuard)
        guard.pid, guard.previous, guard.stopped = 101, previous, threading.Event()
        return guard

    def test_the_other_cameras_client_never_gets_the_focus(self):
        with mock.patch.object(wowclient, "claimed_clients", return_value={"raidcamera": 102}):
            self.assertEqual(self.guard(0).cameras(), {101, 102})

    @unittest.skipUnless(sys.platform == "win32", "windows only")
    def test_it_remembers_the_users_window_and_skips_the_other_camera(self):
        owners = {12: (0, 102), 55: (0, 500)}
        guard, seen = self.guard(7), iter((12, 55, 12))

        def foreground():
            try:
                return next(seen)
            except StopIteration:
                guard.stopped.set()
                return 0

        guard.foreground = foreground
        with mock.patch.object(wowclient, "claimed_clients", return_value={"raidcamera": 102}), \
                mock.patch.object(wowclient, "_owner", side_effect=owners.get), \
                mock.patch.object(wowclient, "FOCUS_POLL_S", 0.0):
            guard._run()
        self.assertEqual(guard.previous, 55)


if __name__ == "__main__":
    unittest.main()
