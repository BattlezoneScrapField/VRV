@{
    # Shared starting preset for generated IA and MPI strategy maps.
    # VSR Stock AIP in the lobby is VSR_, also used by VRV Instant Action.
    NetVars = @{
        ivar0 = 0; ivar1 = 0; ivar2 = 5; ivar3 = 1; ivar5 = 2
        ivar7 = -1; ivar9 = 0; ivar11 = 1; ivar12 = 1
        ivar13 = 102
        ivar14 = 0; ivar15 = 0; ivar16 = 0
        ivar17 = 3; ivar18 = 3; ivar21 = 3; ivar22 = 3
        ivar23 = 0; ivar24 = 0; ivar26 = 180; ivar28 = 0
        ivar29 = 0; ivar30 = 1; ivar32 = 0; ivar50 = 0
        ivar53 = 0; ivar117 = 0; ivar118 = 1; ivar127 = 0
        ivar105 = 0; ivar106 = 30; ivar107 = 12; ivar108 = 2
        ivar109 = 11; ivar110 = 4; ivar111 = 220; ivar112 = 6
        ivar113 = 0; ivar114 = 30
        ivar115 = 0 # MPI damage difficulty: Easy (0), Medium (1), Hard (2).
        ivar122 = 0; ivar123 = 0 # Double HP and Double Ammo: independently Off.
        svar3 = 'VSR_'; svar5 = 'ivrecy_vsr'
        svar6 = 'stratstartingvsr.odf'; svar12 = 'ivrecycpu'
    }
    Instant = @{
        options_instant_string0 = 'VSR_'
        options_instant_string1 = 'ivrecy_vsr'
        options_instant_string2 = 'fvrecy_vsr'
        options_instant_string3 = 'stratstartingvsr.odf'
        options_instant_int5 = 0
        options_instant_bool21 = 4 # Computer Scrap: MAX.
        options_instant_float1 = '180.0'
        options_instant_int28 = 0
        options_instant_int29 = 0
        options_instant_bool0 = 0 # Your Respawn: OFF.
        options_instant_bool3 = 1 # AI Commander: ON.
    }
    InstantShell = @{
        difficulty = 0 # EASY
        computerforce = 0 # SMALL
        playerforce = 0 # SMALL
    }
}
