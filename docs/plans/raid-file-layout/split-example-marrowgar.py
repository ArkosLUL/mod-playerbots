import pathlib
import subprocess
import sys

repo = pathlib.Path(sys.argv[1])
folder = repo / "src/Ai/Raid/ICC/Marrowgar"
rel = "src/Ai/Raid/ICC/Marrowgar/"


def head(name):
    text = subprocess.run(["git", "-C", str(repo), "show", f"80e94bc79^:{rel}{name}"], check=True,
                          capture_output=True, text=True, encoding="utf-8").stdout
    return text.split("\n")


H = head("ICCHelpers_Marrowgar.h")
C = head("ICCHelpers_Marrowgar.cpp")
A = head("ICCActions_Marrowgar.cpp")


def take(src, first, last):
    return src[first - 1:last]


LICENSE = take(C, 1, 5)


def emit(name, parts):
    lines = []
    for part in parts:
        lines += part if isinstance(part, list) else part.split("\n")
    text = "\n".join(lines).rstrip("\n") + "\n"
    (folder / name).write_text(text, encoding="utf-8", newline="\n")
    print("wrote", name)


def guard(name):
    return f"PLAYERBOTS_{name.upper()}_H"


emit("ICCMarrowgarCommon.h", [
    LICENSE, "", f"#ifndef {guard('ICCMarrowgarCommon')}", f"#define {guard('ICCMarrowgarCommon')}", "",
    "#include <cmath>\n#include <vector>\n\n#include \"Define.h\"\n#include \"Group.h\"\n#include \"GroupReference.h\""
    "\n#include \"ICCData.h\"\n#include \"ObjectGuid.h\"\n#include \"Player.h\"\n#include \"Position.h\"",
    "", "class Creature;\nclass PlayerbotAI;\nclass Unit;", "", "namespace IccMarrowgar\n{",
    take(H, 22, 89), "", take(C, 72, 72), "", take(C, 187, 204), "",
    "Player* GetMainTank(Player* bot);\nPosition Offset(Position const& origin, float angle, float distance);\n"
    "Position BaitSlot(Position const& from, size_t index);\n"
    "int32 IndexOf(std::vector<ObjectGuid> const& guids, ObjectGuid guid);\n"
    "bool ClearOf(Position const& spot, std::vector<Position> const& circles, float radius);\n"
    "IccLmPhase ReadPhase(Creature* boss);\nbool IsLmLive(PlayerbotAI* botAI);\n"
    "IccLmPhase GetLmPhase(Player* bot, Creature* boss);",
    "}", "", "#endif",
])

emit("ICCMarrowgarCommon.cpp", [
    LICENSE, "", "#include \"ICCMarrowgarCommon.h\"", "",
    "#include <algorithm>\n\n#include \"Creature.h\"\n#include \"ICCEncounterGate.h\"\n#include \"ICCMarrowgar.h\"\n"
    "#include \"InstanceScript.h\"\n#include \"Map.h\"\n#include \"PlayerbotAI.h\"\n#include \"Playerbots.h\"\n"
    "#include \"RaidObs.h\"",
    "", "namespace IccMarrowgar\n{",
    take(C, 224, 234), "", take(C, 257, 275), "", take(C, 693, 697), "", take(C, 754, 760), "",
    take(C, 831, 839), "", take(C, 864, 873), "", take(C, 1159, 1163), "}",
])

emit("ICCMarrowgarState.h", [
    LICENSE, "", f"#ifndef {guard('ICCMarrowgarState')}", f"#define {guard('ICCMarrowgarState')}", "",
    "#include <unordered_map>\n#include <unordered_set>\n#include <vector>\n\n#include \"ICCMarrowgarCommon.h\"\n"
    "#include \"ObjectGuid.h\"\n#include \"RaidInstanceState.h\"\n#include \"RaidObs.h\"",
    "", "namespace IccMarrowgar\n{",
    take(C, 76, 85), "", take(C, 110, 173), "",
    "extern RaidInstanceState<LmState> lmStates;\n"
    "extern RaidInstanceState<std::unordered_set<ObjectGuid>> lmRtiChecked;", "",
    "LmState* LiveState(PlayerbotAI* botAI);\nbool BossSettled(LmState const& state, uint32 now);\n"
    "uint8 DutyOf(LmState const& state, ObjectGuid guid);\nuint8 AnchorOf(LmState const& state, ObjectGuid guid);\n"
    "int32 UntilMs(uint32 when, uint32 now);\nbool InSliceWindow(LmState const& state, uint32 now);\n"
    "bool SlicingNow(LmState const& state, uint32 now);\nCreature* GetLmBoss(PlayerbotAI* botAI);\n"
    "void TickLmEncounter(PlayerbotAI* botAI);",
    "}", "", "#endif",
])

emit("ICCMarrowgarState.cpp", [
    LICENSE, "", "#include \"ICCMarrowgarState.h\"", "",
    "#include \"Creature.h\"\n#include \"Map.h\"\n#include \"Player.h\"\n#include \"PlayerbotAI.h\"\n#include \"Timer.h\"",
    "", "namespace IccMarrowgar\n{\nnamespace\n{", take(C, 49, 50), take(C, 55, 55), "}", "",
    take(C, 175, 185), "", take(C, 287, 290), "", take(C, 422, 432), "", take(C, 775, 775), "",
    take(C, 798, 805), "", take(C, 841, 862), "}",
])

emit("ICCMarrowgarTick.cpp", [
    LICENSE, "", "#include \"ICCMarrowgarState.h\"", "",
    "#include <algorithm>\n#include <string>\n#include <unordered_map>\n#include <vector>\n\n"
    "#include \"Creature.h\"\n#include \"ICCHelpers_Shared.h\"\n#include \"ICCMarrowgarStands.h\"\n"
    "#include \"Playerbots.h\"\n#include \"RaidDifficulty.h\"\n#include \"RaidHumanTankCall.h\"\n"
    "#include \"RaidTankDefensive.h\"\n#include \"SpellAuras.h\"\n#include \"Timer.h\"",
    "", "namespace IccMarrowgar\n{\nnamespace\n{", take(C, 53, 54), take(C, 70, 71), "", take(C, 206, 206), "",
    take(C, 236, 255), "", take(C, 277, 285), "", take(C, 292, 420), "", take(C, 768, 773), "",
    take(C, 777, 796), "", take(C, 807, 828), "}", "", take(C, 1113, 1157), "}",
])

emit("ICCMarrowgarStands.h", [
    LICENSE, "", f"#ifndef {guard('ICCMarrowgarStands')}", f"#define {guard('ICCMarrowgarStands')}", "",
    "#include \"ICCMarrowgarState.h\"", "", "namespace IccMarrowgar\n{",
    "void ReleaseStand(Player* bot, Stand& stand);\n"
    "void UpdateStand(LmState& state, PlayerbotAI* botAI, Creature* boss, IccLmPhase phase, uint32 now);\n"
    "bool IccLmHoldsStand(PlayerbotAI* botAI);\nbool IccLmHoldsNormalStand(PlayerbotAI* botAI);\n"
    "bool IccLmHoldsStormStand(PlayerbotAI* botAI);\nbool GetLmStandSpot(PlayerbotAI* botAI, Position& spot);\n"
    "bool GetLmStandWalk(PlayerbotAI* botAI, Position& spot);",
    "}", "", "#endif",
])

emit("ICCMarrowgarStands.cpp", [
    LICENSE, "", "#include \"ICCMarrowgarStands.h\"", "",
    "#include <algorithm>\n#include <cmath>\n#include <vector>\n\n#include \"Creature.h\"\n#include \"EncounterHelpers.h\"\n"
    "#include \"ICCMarrowgarColdflame.h\"\n#include \"ICCMarrowgarTargets.h\"\n#include \"Playerbots.h\"\n"
    "#include \"RaidObs.h\"",
    "", "namespace IccMarrowgar\n{\nnamespace\n{", take(C, 56, 56), take(C, 64, 69), "", take(C, 87, 108), "",
    take(C, 434, 568), "", take(C, 609, 621), "}", "", take(C, 570, 607), "", take(C, 946, 987), "}",
])

emit("ICCMarrowgarColdflame.h", [
    LICENSE, "", f"#ifndef {guard('ICCMarrowgarColdflame')}", f"#define {guard('ICCMarrowgarColdflame')}", "",
    "#include <vector>\n\n#include \"ICCMarrowgarCommon.h\"", "", "namespace IccMarrowgar\n{",
    "void GetLmColdflame(PlayerbotAI* botAI, std::vector<Position>& circles);\n"
    "bool IsLmInColdflame(PlayerbotAI* botAI);\n"
    "char const* FindLmDodgeSpot(Player* bot, std::vector<Position> const& circles, Position const* preferNear,\n"
    "                            Position& spot);",
    "}", "", "#endif",
])

dodge = take(A, 124, 160) + take(A, 162, 170)
emit("ICCMarrowgarColdflame.cpp", [
    LICENSE, "", "#include \"ICCMarrowgarColdflame.h\"", "",
    "#include <algorithm>\n#include <list>\n#include <vector>\n\n#include \"CellImpl.h\"\n#include \"Creature.h\"\n"
    "#include \"DynamicObject.h\"\n#include \"EncounterHelpers.h\"\n#include \"GridNotifiers.h\"\n"
    "#include \"GridNotifiersImpl.h\"\n#include \"ICCMarrowgarState.h\"\n#include \"MoveSpline.h\"\n"
    "#include \"Playerbots.h\"\n#include \"RaidObs.h\"\n#include \"SpellMgr.h\"\n#include \"Timer.h\"",
    "", "using namespace EncounterHelpers;", "", "namespace IccMarrowgar\n{\nnamespace\n{",
    take(C, 51, 52), take(C, 57, 63), take(A, 26, 26), "", take(C, 623, 691), "}", "", take(C, 989, 1015), "",
    "char const* FindLmDodgeSpot(Player* bot, std::vector<Position> const& circles, Position const* preferNear,\n"
    "                            Position& spot)\n{",
    dodge, "", "    return spot == Position() ? nullptr : branch;", "}", "}",
])

emit("ICCMarrowgarTargets.h", [
    LICENSE, "", f"#ifndef {guard('ICCMarrowgarTargets')}", f"#define {guard('ICCMarrowgarTargets')}", "",
    "class PlayerbotAI;\nclass Unit;", "", "namespace IccMarrowgar\n{", "Unit* GetLmTarget(PlayerbotAI* botAI);",
    "}", "", "#endif",
])

emit("ICCMarrowgarTargets.cpp", [
    LICENSE, "", "#include \"ICCMarrowgarTargets.h\"", "",
    "#include <algorithm>\n#include <array>\n#include <vector>\n\n#include \"Creature.h\"\n#include \"ICCHelpers_Shared.h\"\n"
    "#include \"ICCMarrowgarState.h\"\n#include \"Playerbots.h\"\n#include \"RaidCombatHelpers.h\"\n"
    "#include \"RaidDirectTargeting.h\"\n#include \"RaidObs.h\"\n#include \"Timer.h\"",
    "", "namespace IccMarrowgar\n{\nnamespace\n{", take(C, 74, 74), "", take(C, 208, 222), "", take(C, 699, 752),
    "}", "", take(C, 875, 944), "}",
])

emit("ICCMarrowgarDefensives.h", [
    LICENSE, "", f"#ifndef {guard('ICCMarrowgarDefensives')}", f"#define {guard('ICCMarrowgarDefensives')}", "",
    "#include \"Define.h\"\n#include \"RaidDefensive.h\"", "", "class PlayerbotAI;", "", "namespace IccMarrowgar\n{",
    "uint32 GetLmTankDefensive(PlayerbotAI* botAI, char const* noteKind);\n"
    "bool IsLmTankDefensiveHeld(PlayerbotAI* botAI);\nvoid LatchLmTankDefensive(PlayerbotAI* botAI);\n"
    "bool GetLmStormHit(PlayerbotAI* botAI, RaidPredictedHit& hit);\nRaidCover GetLmStormCover(PlayerbotAI* botAI);\n"
    "bool IsLmStormCoverHeld(PlayerbotAI* botAI);",
    "}", "", "#endif",
])

emit("ICCMarrowgarDefensives.cpp", [
    LICENSE, "", "#include \"ICCMarrowgarDefensives.h\"", "",
    "#include <algorithm>\n#include <cmath>\n\n#include \"Creature.h\"\n#include \"ICCMarrowgarState.h\"\n"
    "#include \"ICCSeams.h\"\n#include \"Playerbots.h\"\n#include \"RaidObs.h\"\n#include \"RaidTankDefensive.h\"\n"
    "#include \"SpellAuras.h\"\n#include \"SpellInfo.h\"\n#include \"SpellMgr.h\"\n#include \"Timer.h\"",
    "", "namespace IccMarrowgar\n{\nnamespace\n{", take(C, 762, 766), "}", "", take(C, 1017, 1111), "}",
])

emit("ICCMarrowgar.h", [
    LICENSE, "", f"#ifndef {guard('ICCMarrowgar')}", f"#define {guard('ICCMarrowgar')}", "",
    "#include <vector>\n\n#include \"Define.h\"", "", "class PlayerbotAI;", "", "namespace IccMarrowgar\n{",
    "std::vector<uint32> const& GetLmOpenerBosses(PlayerbotAI* botAI);", "}", "", "#endif",
])
