#!/usr/bin/env python3
from __future__ import annotations

import argparse
import http.server
import json
import os
import pathlib
import re
import socketserver
import sys
import urllib.parse

import povpage

OUT_ROOT = pathlib.Path("D:/OBSRecordings/raid-pov")
LIVE_DIR = "_live"
LIVE_TITLE = "title.txt"
PORT = 8770


def parse_range(header: str, size: int) -> tuple[int, int] | None:
    found = re.fullmatch(r"\s*bytes=(\d*)-(\d*)\s*", header)
    if not found or not (found.group(1) or found.group(2)):
        raise ValueError(header)
    if found.group(1):
        start = int(found.group(1))
        end = int(found.group(2)) if found.group(2) else size - 1
    else:
        tail = int(found.group(2))
        if tail == 0:
            return None
        start, end = max(0, size - tail), size - 1
    end = min(end, size - 1)
    if start >= size or start > end:
        return None
    return start, end


def recordings(root: pathlib.Path) -> list[tuple[pathlib.Path, dict]]:
    folders = [f for f in root.iterdir() if f.is_dir() and not f.name.startswith("_")] if root.is_dir() else []
    found = []
    for folder in folders:
        try:
            info = json.loads((folder / "index.json").read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if isinstance(info, dict):
            found.append((folder, info))
    return sorted(found, key=lambda item: (str(item[1].get("date") or ""), item[0].name), reverse=True)


def live_title(live: pathlib.Path) -> str:
    try:
        return (live / LIVE_TITLE).read_text(encoding="utf-8").strip()
    except OSError:
        return live.name


def page(root: pathlib.Path, base: str, query: str = "") -> str:
    streams = [povpage.Stream(stream.parent.name, live_title(stream.parent),
                              f"/{LIVE_DIR}/{urllib.parse.quote(stream.parent.name)}/{stream.name}")
               for stream in sorted((root / LIVE_DIR).glob("*/index.m3u8"))]
    return povpage.page([(folder.name, info) for folder, info in recordings(root)], streams, base, query)


class Handler(http.server.SimpleHTTPRequestHandler):
    root = OUT_ROOT
    extensions_map = {**http.server.SimpleHTTPRequestHandler.extensions_map, ".ts": "video/mp2t"}

    def __init__(self, *args, **kwargs):
        self.remaining: int | None = None
        super().__init__(*args, directory=str(self.root), **kwargs)

    def log_message(self, format, *args):
        pass

    def do_POST(self):
        self.send_error(405)

    do_PUT = do_DELETE = do_POST

    def translate_path(self, path: str) -> str:
        resolved = pathlib.Path(super().translate_path(path)).resolve()
        root = pathlib.Path(self.root).resolve()
        if resolved != root and root not in resolved.parents:
            return str(root / "__refused__")
        return str(resolved)

    def end_headers(self):
        self.send_header("Accept-Ranges", "bytes")
        super().end_headers()

    def send_head(self):
        self.remaining = None
        parts = urllib.parse.urlsplit(self.path)
        if parts.path in ("", "/", "/index.html"):
            body = page(pathlib.Path(self.root), f"http://{self.headers.get('Host', f'localhost:{PORT}')}",
                        parts.query).encode()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            return _Bytes(body)

        path = self.translate_path(self.path)
        header = self.headers.get("Range")
        if not header or os.path.isdir(path):
            return super().send_head()
        try:
            handle = open(path, "rb")
        except OSError:
            self.send_error(404)
            return None
        size = os.fstat(handle.fileno()).st_size
        try:
            span = parse_range(header, size)
        except ValueError:
            handle.close()
            return super().send_head()
        if span is None:
            handle.close()
            self.send_response(416)
            self.send_header("Content-Range", f"bytes */{size}")
            self.send_header("Content-Length", "0")
            self.end_headers()
            return None
        start, end = span
        self.send_response(206)
        self.send_header("Content-Type", self.guess_type(path))
        self.send_header("Content-Range", f"bytes {start}-{end}/{size}")
        self.send_header("Content-Length", str(end - start + 1))
        self.end_headers()
        handle.seek(start)
        self.remaining = end - start + 1
        return handle

    def copyfile(self, source, outputfile):
        if self.remaining is None:
            return super().copyfile(source, outputfile)
        while self.remaining > 0:
            chunk = source.read(min(1 << 16, self.remaining))
            if not chunk:
                break
            outputfile.write(chunk)
            self.remaining -= len(chunk)


class _Bytes:
    def __init__(self, data: bytes):
        self.data = data

    def read(self, size: int = -1) -> bytes:
        data, self.data = (self.data, b"") if size < 0 else (self.data[:size], self.data[size:])
        return data

    def close(self) -> None:
        pass


class Server(http.server.ThreadingHTTPServer):
    daemon_threads = True

    def handle_error(self, request, client_address):
        if sys.exc_info()[0] in (ConnectionResetError, ConnectionAbortedError, BrokenPipeError):
            return
        if sys.stderr:
            super().handle_error(request, client_address)


def make_server(root: pathlib.Path, port: int, host: str = "") -> socketserver.TCPServer:
    handler = type("RootHandler", (Handler,), {"root": root})
    return Server((host, port), handler)


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Read-only web server for the raid videos.")
    parser.add_argument("--out", type=pathlib.Path, default=OUT_ROOT)
    parser.add_argument("--port", type=int, default=PORT)
    args = parser.parse_args(argv)
    if not args.out.is_dir():
        print(f"refused: no folder {args.out}", file=sys.stderr)
        return 2
    with make_server(args.out, args.port) as httpd:
        httpd.serve_forever()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
