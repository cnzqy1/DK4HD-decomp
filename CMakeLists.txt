cmake_minimum_required(VERSION 3.25)

# Keep CMake from injecting unwanted default /MD, /RTC1, or /O2 flags across our hybrid targets
set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

project(DK4HD_Decomp LANGUAGES C CXX RC)

if(NOT MSVC)
    message(FATAL_ERROR "DK4HD matching decompilation requires MSVC v140 (Visual Studio 2015 Update 3). Activate decomp/env.ps1 first.")
endif()

# Clear CMake's default per-config flags so each target owns its exact matching flags
foreach(lang C CXX)
    set(CMAKE_${lang}_FLAGS "/nologo /W3")
    foreach(cfg DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
        set(CMAKE_${lang}_FLAGS_${cfg} "")
    endforeach()
endforeach()
foreach(kind EXE SHARED MODULE)
    set(CMAKE_${kind}_LINKER_FLAGS "/nologo")
    foreach(cfg DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
        set(CMAKE_${kind}_LINKER_FLAGS_${cfg} "")
    endforeach()
endforeach()

set(DK4HD_TOOLS_DIR       "${CMAKE_SOURCE_DIR}/tools")
set(DK4HD_THIRD_PARTY_DIR "${CMAKE_SOURCE_DIR}/third_party")
set(DK4HD_STEAM_DIR       "${DK4HD_THIRD_PARTY_DIR}/steamworks")
set(DK4HD_DXSDK_DIR       "${DK4HD_TOOLS_DIR}/dxsdk_jun10")

option(DK4HD_BUILD_X64              "Build x64 targets (DK4HD_jp.exe, World0.dll, World1.dll, KTGL, KTSL2, libogg, libvorbis, shaders)" ON)
option(DK4HD_BUILD_LAUNCHER         "Build x86 target (DK4HDLauncher.exe)" OFF)

# Sanity check pointer width vs selected targets
if(DK4HD_BUILD_X64 AND NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "DK4HD_BUILD_X64 requires an x64 MSVC v140 environment (run env.ps1 -Arch x64).")
endif()
if(DK4HD_BUILD_LAUNCHER AND NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "DK4HD_BUILD_LAUNCHER requires an x86 MSVC v140 environment (run env.ps1 -Arch x86).")
endif()

# ==============================================================================
# x64 Targets: DK4HD_jp.exe + static libs + World0.dll + World1.dll + Shaders
# ==============================================================================
if(DK4HD_BUILD_X64)
    # Shared flags for Release /O2 /MT static libraries linked into DK4HD_jp.exe:
    # - ktgl:  /O2 /Oi /Gy /GF /MT /GS /sdl- /EHs-c- /GR- /Zi (0 RTTI COLs, 0 __CxxFrameHandler3, 163 /GS sites)
    # - ktsl2: /O2 /Oi /Gy /GF /MT /GS /sdl- /EHsc /GR- /Zi   (0 RTTI COLs, 943 __CxxFrameHandler3, 102 /GS sites)
    # - libogg & libvorbis: /O2 /Oi /Gy /GF /MT /GS- /Zi
    set(DK4HD_STATICLIB_CFLAGS
        /O2 /Oi /Gy /GF /MT /GS /sdl- /Zi /wd4005
        /DWIN32 /D_WIN64 /DNDEBUG /D_MBCS /D_CRT_SECURE_NO_WARNINGS /DDIRECTINPUT_VERSION=0x0800
    )
    set(DK4HD_KTGL_CXXFLAGS
        ${DK4HD_STATICLIB_CFLAGS} /EHs-c- /GR-
    )
    set(DK4HD_KTSL2_CXXFLAGS
        ${DK4HD_STATICLIB_CFLAGS} /EHsc /GR-
    )
    set(DK4HD_THIRD_PARTY_CFLAGS_BASE
        /O2 /Oi /Gy /GF /MT /Zi /Zc:inline /wd4005
        /DWIN32 /D_WIN64 /DNDEBUG /D_MBCS /D_CRT_SECURE_NO_WARNINGS /DDIRECTINPUT_VERSION=0x0800
    )
    set(DK4HD_THIRD_PARTY_CFLAGS
        ${DK4HD_THIRD_PARTY_CFLAGS_BASE} /GS-
    )

    # The KTSL2 middleware bundle (ktsl2 + vorbisfile.c + libvorbis + libogg) was compiled with the pre-KB3165756
    # compiler (19.00.24210), not the game's 19.00.24215.1: KB3165756's sqrt codegen fix inserts an `xorps` before
    # sqrtss that the original lacks (ktsl2 EmitterListenerInfo::Update 0x1403e1000, libvorbis setup_tone_curves
    # 0x14045d280). libogg is codegen-neutral and follows its bundle (linked right after ktsl2, vorbisfile.c inside the
    # ktsl2 range). cl.exe 19.00.24215.1 is routed to the 24210 front/back ends kept in
    # tools/msvc140/VC/bin/amd64_prekb24210 (objects verified identical to a real 24210 build).
    file(TO_NATIVE_PATH "${DK4HD_TOOLS_DIR}/msvc140/VC/bin/amd64_prekb24210" DK4HD_PREKB_DIR)
    set(DK4HD_PREKB_FLAGS
        "/B1${DK4HD_PREKB_DIR}\\c1.dll" "/Bx${DK4HD_PREKB_DIR}\\c1xx.dll" "/B2${DK4HD_PREKB_DIR}\\c2.dll")

    # --- libogg 1.3.2 (static, /O2 /Oi /Gy /GF /MT /GS-) ---
    add_library(libogg STATIC
        "${DK4HD_THIRD_PARTY_DIR}/libogg/src/bitwise.c"
        "${DK4HD_THIRD_PARTY_DIR}/libogg/src/framing.c"
    )
    target_include_directories(libogg PUBLIC "${DK4HD_THIRD_PARTY_DIR}/libogg/include")
    target_compile_options(libogg PRIVATE ${DK4HD_THIRD_PARTY_CFLAGS} ${DK4HD_PREKB_FLAGS})

    # --- libvorbis 1.3.4 (static, /O2 /Oi /Gy /GF /MT /GS-; vorbisfile.c uses /GS, see below) ---
    set(DK4HD_LIBVORBIS_NO_GS_SRCS
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/analysis.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/bitrate.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/block.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/codebook.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/envelope.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/floor0.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/floor1.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/info.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/lookup.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/lpc.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/lsp.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/mapping0.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/mdct.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/psy.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/registry.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/res0.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/sharedbook.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/smallft.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/synthesis.c"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/window.c"
    )
    add_library(libvorbis STATIC
        ${DK4HD_LIBVORBIS_NO_GS_SRCS}
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/vorbisfile.c"
    )
    target_include_directories(libvorbis PUBLIC
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/include"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib"
    )
    target_link_libraries(libvorbis PUBLIC libogg)
    target_compile_options(libvorbis PRIVATE ${DK4HD_THIRD_PARTY_CFLAGS_BASE} /wd4244 /wd4267 /wd4305 ${DK4HD_PREKB_FLAGS})
    set_source_files_properties(${DK4HD_LIBVORBIS_NO_GS_SRCS} PROPERTIES
        COMPILE_OPTIONS "/GS-"
    )
    # vorbisfile.c sits in the ktsl2_ogg_decoder address range (0x140429510..0x14042fa8c) and was compiled with /GS
    set_source_files_properties("${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib/vorbisfile.c" PROPERTIES
        COMPILE_OPTIONS "/GS"
    )

    # --- KTGL 2.7.6 (static, /O2 /Oi /Gy /GF /MT /GS /EHs-c- /GR-) ---
    add_library(ktgl STATIC
        src/ktgl/ktgl_core.cpp
        src/ktgl/ktgl_data.cpp
        src/ktgl/ktgl_dx11_cmd.cpp
        src/ktgl/ktgl_dx11_device.cpp          # 0x1402ec560..0x1402f8aad
        src/ktgl/ktgl_dx11_rendertarget.cpp    # 0x1402f8ae0..0x1402f9488 (split: own .rdata block)
        src/ktgl/ktgl_dx11_device_res.cpp      # 0x1402f94d0..0x1402fbfd5 (split: own .rdata block)
        src/ktgl/ktgl_dx11_shader.cpp
        src/ktgl/ktgl_fs.cpp                   # KtFsCore, KtFsMount      0x1402b8020..0x1402bcce4
        src/ktgl/ktgl_fs_device.cpp            # KtFsDevice + worker      0x1402bcd10..0x1402c0638 (split)
        src/ktgl/ktgl_fs_cache.cpp             # caches, handles, utils   0x1402c0660..0x1402cbfd8 (split);
                                               # + KtFsManager facade wrappers 0x1402b5ef0, 0x1402b6100..0x1402b62f0
                                               #   (a TU apart from their KtFsFileReader callers, as in the original)
        src/ktgl/ktgl_hud.cpp
        src/ktgl/ktgl_sound_bridge.cpp
        src/ktgl/ktgl_thread_input.cpp
    )
    target_include_directories(ktgl PRIVATE src/ktgl)
    target_compile_options(ktgl PRIVATE ${DK4HD_KTGL_CXXFLAGS})

    # --- KTSL2 (static, /O2 /Oi /Gy /GF /MT /GS /EHsc /GR-) ---
    add_library(ktsl2 STATIC
        src/ktsl2/ktsl2_bank_playback.cpp
        src/ktsl2/ktsl2_codec_buffers.cpp
        src/ktsl2/ktsl2_data.cpp
        src/ktsl2/ktsl2_dsp_effects.cpp
        src/ktsl2/ktsl2_dsp_filters.cpp
        src/ktsl2/ktsl2_dsp_mixer.cpp
        src/ktsl2/ktsl2_engine_core.cpp
        src/ktsl2/ktsl2_engine_graph.cpp
        src/ktsl2/ktsl2_mf_decoder.cpp
        src/ktsl2/ktsl2_ogg_decoder.cpp
        src/ktsl2/ktsl2_platform_audio.cpp     # 0x140410000..0x14041ad80
        src/ktsl2/ktsl2_platform_engine.cpp    # 0x14041ae00..0x14041c9c0 (split: own .xdata/vtable run)
        src/ktsl2/ktsl2_platform_bus.cpp       # 0x14041ca80..0x140424360 (split)
        src/ktsl2/ktsl2_stream_thread.cpp
        src/ktsl2/ktsl2_sync.cpp
        src/ktsl2/ktsl2_xapobase.cpp
    )
    target_include_directories(ktsl2 PRIVATE src/ktsl2)
    target_link_libraries(ktsl2 PUBLIC libvorbis)
    target_compile_options(ktsl2 PRIVATE ${DK4HD_KTSL2_CXXFLAGS} ${DK4HD_PREKB_FLAGS})  # pre-KB bundle (see libogg)

    # --- DK4HD_jp.exe (x64, game code /Od /RTCs /GF /MT /DNDEBUG + /INCREMENTAL) ---
    # NOTE: Never add src/dk4hd/Base to -I (Base/String.h would shadow UCRT <string.h> on Windows!)
    set(DK4HD_GAME_INCLUDES
        src/dk4hd
        src/ktgl
        src/ktsl2
        "${DK4HD_STEAM_DIR}/include"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/include"
        "${DK4HD_THIRD_PARTY_DIR}/libvorbis/lib"
        "${DK4HD_THIRD_PARTY_DIR}/libogg/include"
    )
    set(DK4HD_GAME_CXXFLAGS
        /Od /RTCs /GF /MT /GS /sdl- /EHsc /GR /Zi /wd4005
        /source-charset:.932 /execution-charset:.932
        /DWIN32 /D_WIN64 /DNDEBUG /D_WINDOWS /D_MBCS /D_CRT_SECURE_NO_WARNINGS /DDIRECTINPUT_VERSION=0x0800
    )

    # Full-link DK4HD_jp.exe: all 116 decompiled game TUs + canonical globals + Win32 resources & manifest
    set(DK4HD_GAME_SRCS
        src/dk4hd/AcrossGame.cpp
        src/dk4hd/Base/App.cpp
        src/dk4hd/Base/Balloon.cpp
        src/dk4hd/Base/Config.cpp
        src/dk4hd/Base/D3DManager.cpp
        src/dk4hd/Base/DDrawManager.cpp
        src/dk4hd/Base/DInputManager.cpp
        src/dk4hd/Base/DisplayManager.cpp
        src/dk4hd/Base/Dk4Mouse.cpp
        src/dk4hd/Base/File.cpp
        src/dk4hd/Base/Font.cpp
        src/dk4hd/Base/InputManager.cpp
        src/dk4hd/Base/KanjiManager.cpp
        src/dk4hd/Base/KtglWrapper.cpp
        src/dk4hd/Base/MainWindow.cpp
        src/dk4hd/Base/SimpleList.cpp
        src/dk4hd/Base/Sprite.cpp
        src/dk4hd/Base/String.cpp
        src/dk4hd/Base/Surface.cpp
        src/dk4hd/Base/SurfaceSprite.cpp
        src/dk4hd/Base/TextArea.cpp
        src/dk4hd/Base/Texture.cpp
        src/dk4hd/Base/TextureSprite.cpp
        src/dk4hd/dk4_globals.cpp
        src/dk4hd/Cabin.cpp
        src/dk4hd/CaptionSurfaceSprite.cpp
        src/dk4hd/CatchGame.cpp
        src/dk4hd/Character.cpp
        src/dk4hd/CharacterPushButton.cpp
        src/dk4hd/ChurchGame.cpp
        src/dk4hd/CoinGame.cpp
        src/dk4hd/CombatCrew.cpp
        src/dk4hd/CombatScreen.cpp
        src/dk4hd/CombatSingle.cpp
        src/dk4hd/Culture.cpp
        src/dk4hd/DeckCharaAnime.cpp
        src/dk4hd/DeckPersonnel.cpp
        src/dk4hd/DeckRemodel.cpp
        src/dk4hd/DeckShip.cpp
        src/dk4hd/DiscoverTitle.cpp
        src/dk4hd/DivideCrew.cpp
        src/dk4hd/DllManager.cpp
        src/dk4hd/Event.cpp
        src/dk4hd/EventAnimation.cpp
        src/dk4hd/EventData.cpp
        src/dk4hd/EventScript.cpp
        src/dk4hd/EventUpdate.cpp
        src/dk4hd/EventSeeker.cpp
        src/dk4hd/Fleet.cpp
        src/dk4hd/FleetInformationView.cpp
        src/dk4hd/Force.cpp
        src/dk4hd/ForceInformationView.cpp
        src/dk4hd/Dk4Game.cpp
        src/dk4hd/GameMenu.cpp
        src/dk4hd/Gun.cpp
        src/dk4hd/Item.cpp
        src/dk4hd/ItemInformationView.cpp
        src/dk4hd/Junction.cpp
        src/dk4hd/ListView.cpp
        src/dk4hd/MenuBase.cpp
        src/dk4hd/Message.cpp
        src/dk4hd/MobileShip.cpp
        src/dk4hd/MpBar.cpp
        src/dk4hd/MpDock.cpp
        src/dk4hd/MpGuild.cpp
        src/dk4hd/MpInn.cpp
        src/dk4hd/MpPalace.cpp
        src/dk4hd/MpPlaza.cpp
        src/dk4hd/MpPort.cpp
        src/dk4hd/MpRemains.cpp
        src/dk4hd/MpShipyard.cpp
        src/dk4hd/OldMap.cpp
        src/dk4hd/NimGame.cpp
        src/dk4hd/OceanMapData.cpp
        src/dk4hd/OceanScene.cpp
        src/dk4hd/Person.cpp
        src/dk4hd/PersonInformationView.cpp
        src/dk4hd/OrganizeLoad.cpp
        src/dk4hd/RatGame.cpp
        src/dk4hd/Remains.cpp
        src/dk4hd/Request.cpp
        src/dk4hd/RouteNavigator.cpp
        src/dk4hd/RouteMap.cpp
        src/dk4hd/SaveDataFile.cpp
        src/dk4hd/Scene.cpp
        src/dk4hd/SceneManager.cpp
        src/dk4hd/Scheme.cpp
        src/dk4hd/ScreenEffect.cpp
        src/dk4hd/ScrollBar.cpp
        src/dk4hd/SeaAreaMap.cpp
        src/dk4hd/SeaAreaScene.cpp
        src/dk4hd/SelectObject.cpp
        src/dk4hd/SelectScenario.cpp
        src/dk4hd/SelectShip.cpp
        src/dk4hd/Ship.cpp
        src/dk4hd/ShipArrange.cpp
        src/dk4hd/ShipType.cpp
        src/dk4hd/Sound.cpp
        src/dk4hd/StoneWallGame.cpp
        src/dk4hd/RingStringBuffer.cpp
        src/dk4hd/ScreenMasker.cpp
        src/dk4hd/SurfaceSpriteView.cpp
        src/dk4hd/TextPad.cpp
        src/dk4hd/Town.cpp
        src/dk4hd/TownInformationView.cpp
        src/dk4hd/TownScene.cpp
        src/dk4hd/Trade.cpp
        src/dk4hd/TradingView.cpp
        src/dk4hd/TradingItem.cpp
        src/dk4hd/ValuePad.cpp
        src/dk4hd/View.cpp
        src/dk4hd/ViewManager.cpp
        src/dk4hd/Village.cpp
        src/dk4hd/WaterGame.cpp
        src/dk4hd/World.cpp
        src/dk4hd/WorldData.cpp
        src/dk4hd/Zodiac.cpp
    )
    add_executable(DK4HD_jp WIN32
        ${DK4HD_GAME_SRCS}
        src/dk4hd/dk4hd.rc
    )
    set(game_manifest "${CMAKE_CURRENT_SOURCE_DIR}/src/dk4hd/dk4hd.manifest")
    set_property(TARGET DK4HD_jp APPEND PROPERTY LINK_DEPENDS "${game_manifest}")
    target_include_directories(DK4HD_jp PRIVATE ${DK4HD_GAME_INCLUDES})
    target_compile_options(DK4HD_jp PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:${DK4HD_GAME_CXXFLAGS}>"
        "$<$<COMPILE_LANGUAGE:RC>:/c65001>"
    )
    target_link_options(DK4HD_jp PRIVATE
        # link.exe appends the merged manifest after the .rc payloads, as in the original.
        /INCREMENTAL /DEBUG /MANIFEST:NO /MANIFEST:EMBED "/MANIFESTINPUT:${game_manifest}"
        /MACHINE:X64 /SUBSYSTEM:WINDOWS,6.00
        /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT /TSAWARE
    )
    target_link_libraries(DK4HD_jp PRIVATE
        ktgl
        ktsl2
        libvorbis
        libogg
        "${DK4HD_STEAM_DIR}/lib/win64/steam_api64.lib"
        d3d11.lib
        d3dcompiler.lib
        dinput8.lib
        xinput.lib
        dxguid.lib
        mfplat.lib
        mfuuid.lib
        wmcodecdspuuid.lib
        dwmapi.lib
        imm32.lib
        version.lib
        ole32.lib
        shell32.lib
        advapi32.lib
        gdi32.lib
        user32.lib
        kernel32.lib
    )

    # --- JP/World0.dll & JP/World1.dll (x64 Debug DLL: /Od /MTd /D_DEBUG, NO /RTC, /INCREMENTAL) ---
    foreach(wname World0 World1)
        string(TOLOWER "${wname}" wlower)
        add_library(${wname} SHARED
            "src/world/${wlower}.cpp"
            "src/world/world.def"
        )
        set_target_properties(${wname} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/JP"
            PDB_OUTPUT_DIRECTORY     "${CMAKE_BINARY_DIR}/JP"
            MSVC_RUNTIME_LIBRARY     "MultiThreadedDebug"
        )
        target_compile_options(${wname} PRIVATE
            /Od /Gy /Gw /GS /sdl- /EHsc /GR /Zi
            /source-charset:.932 /execution-charset:.932
            /DWIN32 /D_WIN64 /D_DEBUG /D_WINDOWS /D_USRDLL /D_MBCS
        )
        # The retail CodeView path; its size also determines the placement of the unwind records.
        target_link_options(${wname} PRIVATE "/PDBALTPATH:F:\\work\\daikoukai4\\svn\\trunk\\Source\\DK4PK\\JP\\${wname}.pdb")
        # /MANIFEST:NO disables CMake's external mt.exe manifest pass. The
        # following /MANIFEST:EMBED lets link.exe generate the retail DLL manifest.
        target_link_options(${wname} PRIVATE
            /INCREMENTAL /DEBUG /MANIFEST:NO /MANIFEST:EMBED
            /MACHINE:X64 /SUBSYSTEM:WINDOWS,6.00
            /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT
        )
        target_link_libraries(${wname} PRIVATE kernel32.lib)
    endforeach()

    # fxc uses the on-disk source path in SDBG. The SDK compiler API accepts the
    # original logical filename even when the checkout is on another drive.
    add_executable(compile_dk4_shader EXCLUDE_FROM_ALL src/shaders/compile_shader.cpp)
    target_compile_options(compile_dk4_shader PRIVATE /EHsc)
    target_link_libraries(compile_dk4_shader PRIVATE "${DK4HD_DXSDK_DIR}/Lib/x64/d3dcompiler.lib")
    set(SHADER_OUT_DIR "${CMAKE_BINARY_DIR}/res")
    function(dk4hd_shader source output profile)
        add_custom_command(
            OUTPUT "${SHADER_OUT_DIR}/${output}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${SHADER_OUT_DIR}"
            COMMAND compile_dk4_shader "${CMAKE_CURRENT_SOURCE_DIR}/src/shaders/${source}"
                    "C:\\Project\\KTGL\\sample\\basic\\for_dx11\\${source}" "${profile}" "${SHADER_OUT_DIR}/${output}"
            DEPENDS compile_dk4_shader "${CMAKE_CURRENT_SOURCE_DIR}/src/shaders/${source}"
            VERBATIM
        )
    endfunction()
    dk4hd_shader(basic.vsh basic.vpo vs_5_0)
    dk4hd_shader(basic.fsh basic.fpo ps_5_0)
    add_custom_target(shaders ALL
        DEPENDS "${SHADER_OUT_DIR}/basic.vpo" "${SHADER_OUT_DIR}/basic.fpo"
    )
endif()

# ==============================================================================
# x86 Target: DK4HDLauncher.exe (Release static Unicode MFC + /O2 /MT /INCREMENTAL)
# ==============================================================================
if(DK4HD_BUILD_LAUNCHER)
    # Source directory of the launcher (src/launcher unless set otherwise)
    set(DK4HD_LAUNCHER_SRC "src/launcher" CACHE PATH "Launcher source directory")
    # The original project (F:\work\daikoukai4\svn\trunk\Launcher, configuration Release_steam) is a Visual Studio
    # MFC project: every TU uses the precompiled header stdafx.h (stdafx.cpp creates it and its object is linked
    # right after the application TU) and /Zc:inline (the IDE default). Evidence: the
    # original holds one copy of the dynamic initializers of the ATL globals the header defines
    # (CAtlStringMgr::isInitialized, _AtlComModule, _AtlWinModule), placed after launcher.cpp's own, and none of the
    # unreferenced inline functions a /Zc:inline- object carries, so MFC's own copies of the inline functions are
    # the ones linked.
    set(DK4HD_LAUNCHER_PCH_SRC ${DK4HD_LAUNCHER_SRC}/stdafx.cpp)
    set(DK4HD_LAUNCHER_EH_SRCS
        ${DK4HD_LAUNCHER_SRC}/launcher.cpp
        ${DK4HD_LAUNCHER_SRC}/Registry.cpp
        ${DK4HD_LAUNCHER_SRC}/MutexObject.cpp
        ${DK4HD_LAUNCHER_SRC}/DK4HDLauncherCommandLineInfo.cpp
        ${DK4HD_LAUNCHER_SRC}/OuterConfig.cpp
        ${DK4HD_LAUNCHER_SRC}/TransparentStatic.cpp
        ${DK4HD_LAUNCHER_SRC}/BaseView.cpp
        ${DK4HD_LAUNCHER_SRC}/ConfigDK4HDDlg.cpp
        ${DK4HD_LAUNCHER_SRC}/LauncherButton.cpp
        ${DK4HD_LAUNCHER_SRC}/MainFrame.cpp
        ${DK4HD_LAUNCHER_SRC}/DK4HDLauncherView.cpp
    )
    set(DK4HD_LAUNCHER_RC ${DK4HD_LAUNCHER_SRC}/launcher.rc)
    # Source order = link order = address order of the original's objects
    add_executable(DK4HDLauncher WIN32
        ${DK4HD_LAUNCHER_SRC}/launcher.cpp
        ${DK4HD_LAUNCHER_PCH_SRC}
        ${DK4HD_LAUNCHER_SRC}/CommonUtil.cpp
        ${DK4HD_LAUNCHER_SRC}/Registry.cpp
        ${DK4HD_LAUNCHER_SRC}/MutexObject.cpp
        ${DK4HD_LAUNCHER_SRC}/DK4HDLauncherCommandLineInfo.cpp
        ${DK4HD_LAUNCHER_SRC}/OuterConfig.cpp
        ${DK4HD_LAUNCHER_SRC}/TransparentStatic.cpp
        ${DK4HD_LAUNCHER_SRC}/BaseView.cpp
        ${DK4HD_LAUNCHER_SRC}/ConfigDK4HDDlg.cpp
        ${DK4HD_LAUNCHER_SRC}/LauncherButton.cpp
        ${DK4HD_LAUNCHER_SRC}/MainFrame.cpp
        ${DK4HD_LAUNCHER_SRC}/DK4HDLauncherView.cpp
        "${DK4HD_LAUNCHER_RC}"
        ${DK4HD_LAUNCHER_SRC}/launcher.manifest
    )
    target_include_directories(DK4HDLauncher PRIVATE
        "${DK4HD_LAUNCHER_SRC}"
        "${DK4HD_STEAM_DIR}/include"
    )
    target_compile_definitions(DK4HDLauncher PRIVATE
        WIN32 NDEBUG _WINDOWS UNICODE _UNICODE _CRT_SECURE_NO_WARNINGS
    )
    target_compile_options(DK4HDLauncher PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:/O2;/Oi;/Oy-;/GF;/MT;/arch:SSE2;/GS;/sdl-;/GR;/Zi;/Zc:inline>"
        "$<$<COMPILE_LANGUAGE:RC>:/c65001>"
    )
    # Precompiled header: stdafx.cpp creates it (/Yc), every other TU uses it (/Yu)
    set(DK4HD_LAUNCHER_PCH "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/DK4HDLauncher.dir/stdafx.pch")
    set(DK4HD_LAUNCHER_YU "/Yustdafx.h;/Fp${DK4HD_LAUNCHER_PCH}")
    set_source_files_properties(${DK4HD_LAUNCHER_PCH_SRC} PROPERTIES
        COMPILE_OPTIONS "/EHsc;/Gy;/Ycstdafx.h;/Fp${DK4HD_LAUNCHER_PCH}"
        OBJECT_OUTPUTS "${DK4HD_LAUNCHER_PCH}"
    )
    # Every TU is /EHsc. CommonUtil.cpp is the one TU without /Gy (its functions are one contribution in source
    # order, with direct calls between them); its functions carry no unwind frames because they are declared
    # throw(), while the CString::Left it instantiates is the /EHsc form (construction flag for the returned value).
    set_source_files_properties(${DK4HD_LAUNCHER_EH_SRCS} PROPERTIES
        COMPILE_OPTIONS "/EHsc;/Gy;${DK4HD_LAUNCHER_YU}"
        OBJECT_DEPENDS "${DK4HD_LAUNCHER_PCH}"
    )
    set_source_files_properties(${DK4HD_LAUNCHER_SRC}/CommonUtil.cpp PROPERTIES
        COMPILE_OPTIONS "/EHsc;/Gy-;${DK4HD_LAUNCHER_YU}"
        OBJECT_DEPENDS "${DK4HD_LAUNCHER_PCH}"
    )
    target_link_options(DK4HDLauncher PRIVATE
        /INCREMENTAL /DEBUG
        /MACHINE:X86 /SUBSYSTEM:WINDOWS,6.00
        /SAFESEH /DYNAMICBASE /NXCOMPAT /TSAWARE
        /ENTRY:wWinMainCRTStartup
    )
    # Libraries: only d3d9.lib and version.lib are named on the link line. Everything else comes from the
    # /DEFAULTLIB directives of the objects (MFC/ATL headers: uafxcw, libcmt, kernel32, user32, gdi32, msimg32,
    # comdlg32, winspool, advapi32, shell32, comctl32, shlwapi, uxtheme, windowscodecs, uuid, atls, ole32,
    # oleaut32, libcpmt; then `#pragma comment(lib, "steam_api.lib")` in launcher.cpp; then the directives of
    # the MFC library members: oledlg, gdiplus, imm32, winmm, oleacc). This is the DLL order of the original's
    # import directory: d3d9, version, kernel32, user32, gdi32, msimg32, winspool, advapi32, shell32, shlwapi,
    # uxtheme, ole32, oleaut32, steam_api, oledlg, gdiplus, imm32, winmm, oleacc.
    set(CMAKE_CXX_STANDARD_LIBRARIES "")
    set(CMAKE_C_STANDARD_LIBRARIES "")
    target_link_directories(DK4HDLauncher PRIVATE "${DK4HD_STEAM_DIR}/lib/win32")
    target_link_libraries(DK4HDLauncher PRIVATE
        d3d9.lib
        version.lib
    )
endif()
