local PREFIX = "DCSPEC"
local VIEWS = { follow = 3, overhead = 4 }
local MIN_BACKGROUND_FPS = 30
local APPLY_DELAY = 0.5

local RECORDING_CVARS = {
    nameplateShowFriends = "1",
    nameplateShowFriendlyTotems = "0",
    nameplateShowFriendlyPets = "0",
    nameplateShowFriendlyGuardians = "0",
    UnitNameFriendlyTotemName = "0",
    UnitNameFriendlyPetName = "0",
    UnitNameFriendlyGuardianName = "0",
    UnitNameNPC = "0",
}

local saved
local pendingView
local pendingAt

local function Print(text)
    DEFAULT_CHAT_FRAME:AddMessage("|cff66ccffRaidPov|r " .. text)
end

local function ApplyView(index)
    -- second call snaps it, the first only starts a glide
    SetView(index)
    SetView(index)
end

local function Begin()
    if saved then
        return
    end

    saved = { ui = UIParent:IsShown(), fpsBk = GetCVar("maxFPSBk"), cvars = {} }
    UIParent:Hide()
    for name, value in pairs(RECORDING_CVARS) do
        local ok, old = pcall(GetCVar, name)
        if ok and old then
            saved.cvars[name] = old
            SetCVar(name, value)
        end
    end
    if (tonumber(saved.fpsBk) or 0) < MIN_BACKGROUND_FPS then
        SetCVar("maxFPSBk", tostring(MIN_BACKGROUND_FPS))
    end
end

local function Finish()
    pendingView = nil
    if not saved then
        return
    end

    for name, value in pairs(saved.cvars) do
        SetCVar(name, value)
    end
    SetCVar("maxFPSBk", saved.fpsBk)
    if saved.ui then
        UIParent:Show()
    end
    saved = nil
end

local timer = CreateFrame("Frame")
timer:Hide()
timer:SetScript("OnUpdate", function(self)
    if GetTime() < pendingAt then
        return
    end
    self:Hide()
    if pendingView then
        ApplyView(pendingView)
        pendingView = nil
    end
end)

local function Show(view)
    Begin()
    pendingView = VIEWS[view]
    pendingAt = GetTime() + APPLY_DELAY
    timer:Show()
end

local frame = CreateFrame("Frame")
frame:RegisterEvent("CHAT_MSG_ADDON")
frame:SetScript("OnEvent", function(_, _, prefix, message, channel, sender)
    if prefix ~= PREFIX or channel ~= "WHISPER" or sender ~= UnitName("player") then
        return
    end
    if not (RaidPovCharDB and RaidPovCharDB.enabled) then
        return
    end

    local event = strsplit("\t", message)
    if event == "follow" then
        Show("follow")
    elseif event == "free" then
        Show("overhead")
    elseif event == "off" then
        Finish()
    end
end)

SLASH_RAIDPOV1 = "/pov"
SlashCmdList.RAIDPOV = function(input)
    RaidPovCharDB = RaidPovCharDB or {}
    local cmd, arg = strsplit(" ", strlower(strtrim(input or "")), 2)

    if cmd == "on" or cmd == "off" then
        RaidPovCharDB.enabled = cmd == "on"
        Print("recording camera " .. (RaidPovCharDB.enabled and "on for this character." or "off."))
    elseif cmd == "save" and VIEWS[arg] then
        SaveView(VIEWS[arg])
        Print("saved the " .. arg .. " view.")
    elseif cmd == "test" and VIEWS[arg] then
        Show(arg)
    elseif cmd == "end" then
        Finish()
    else
        Print("/pov on|off, /pov save follow|overhead, /pov test follow|overhead, /pov end")
    end
end
