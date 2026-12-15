// Кубань: Война — порт Warcraft III; прототип JASS для импорта в триггерную систему.
// Не готовая standalone-карта. Используется стандартный Warcraft III object ID Hpal временно.
globals
    unit kwEston = null
    integer kwStage = 0
    real kwEstonManaRegenPerSecond = 0.30
    timer kwManaTimer = null
endglobals

function KW_ManaTick takes nothing returns nothing
    local real mana
    local real maxMana
    if kwEston == null or GetUnitTypeId(kwEston) == 0 then
        return
    endif
    if GetUnitState(kwEston, UNIT_STATE_LIFE) <= 0.405 then
        return
    endif
    // Отменяем штатную регенерацию маны через Object Editor: Mana Regen = 0.
    set mana = GetUnitState(kwEston, UNIT_STATE_MANA)
    set maxMana = GetUnitState(kwEston, UNIT_STATE_MAX_MANA)
    call SetUnitState(kwEston, UNIT_STATE_MANA, RMinBJ(maxMana, mana + kwEstonManaRegenPerSecond))
endfunction

function KW_Start takes nothing returns nothing
    // Прототип стартового героя; заменить на кастомный Rawcode Эстона.
    set kwEston = CreateUnit(Player(0), 'Hpal', 0.00, 0.00, 270.00)
    call SetHeroLevel(kwEston, 1, false)
    call SetUnitState(kwEston, UNIT_STATE_MANA, 35.00)
    set kwManaTimer = CreateTimer()
    call TimerStart(kwManaTimer, 1.00, true, function KW_ManaTick)
    call DisplayTextToPlayer(Player(0), 0.0, 0.0, "Кубань: Война — прототип порта. Цель: создать базу, удержать оборону и выполнить задание.")
endfunction

// Вызывать KW_Start из Map Initialization либо из Main после настройки игроков.
// В Object Editor установить базовую регенерацию маны Эстона в 0.
