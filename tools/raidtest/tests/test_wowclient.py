from __future__ import annotations

import pathlib
import sys
import tempfile
import unittest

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


class SavedView(unittest.TestCase):
    def test_a_saved_view_is_read_from_the_account_cache(self):
        with tempfile.TemporaryDirectory() as folder:
            client = pathlib.Path(folder)
            cache = client / "WTF" / "Account" / "ADMIN" / "config-cache.wtf"
            cache.parent.mkdir(parents=True)
            cache.write_bytes(b'SET cameraDistanceC "12.0"\r\nSET cameraDistanceD "15.000000"\r\n'
                              b'SET cameraPitchD "88.400004"\r\n')
            self.assertEqual(wowclient.saved_view(client, "admin", 4), (15.0, 88.400004))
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
            path = pathlib.Path(folder) / "camera.dpapi"
            wowclient.save_credentials("ADMIN", "s3cret-pw", path)
            self.assertNotIn(b"s3cret-pw", path.read_bytes())
            self.assertEqual(wowclient.load_credentials(path), ("ADMIN", "s3cret-pw"))

    def test_nothing_stored_reads_as_none(self):
        with tempfile.TemporaryDirectory() as folder:
            self.assertIsNone(wowclient.load_credentials(pathlib.Path(folder) / "none.dpapi"))


if __name__ == "__main__":
    unittest.main()
