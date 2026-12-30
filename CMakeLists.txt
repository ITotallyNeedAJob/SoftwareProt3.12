cmake_minimum_required(VERSION 3.16)
project(vmp312_gold VERSION 3.12.0.2903 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()
set(CMAKE_CONFIGURATION_TYPES "Debug;Release;Release-static;RelWithDebInfo;MinSizeRel" CACHE STRING "" FORCE)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  set(CMAKE_CXX_FLAGS_RELEASE_STATIC "-DNDEBUG -O2" CACHE STRING "" FORCE)
  set(CMAKE_CXX_FLAGS_RELEASE "-DNDEBUG -O2" CACHE STRING "" FORCE)
else()
  set(CMAKE_CXX_FLAGS_RELEASE_STATIC "/DNDEBUG" CACHE STRING "" FORCE)
endif()
set(VMP_STRICT_CXX_OPTIONS_TEXT "-Wall -Wextra -Werror")
separate_arguments(VMP_STRICT_CXX_OPTIONS NATIVE_COMMAND "${VMP_STRICT_CXX_OPTIONS_TEXT}")
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  foreach(VMP_STRICT_FLAG IN LISTS VMP_STRICT_CXX_OPTIONS)
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:${VMP_STRICT_FLAG}>)
  endforeach()
else()
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
  add_compile_options(/std:c++17 /W4 /WX /O2)
endif()
set(VMP_BUILD_ROOT_LABEL "vmp-local" CACHE STRING "Neutral build label embedded in binaries")
add_compile_definitions(VMP_VERSION_STRING="3.12.0.2903" VMP_BUILD_ROOT_LABEL="${VMP_BUILD_ROOT_LABEL}" VMP_BUILD_CONFIG="$<CONFIG>")
set(VMP_ADDONS "${CMAKE_CURRENT_SOURCE_DIR}/addons")
set(VMP_WORK_DEFAULT "${CMAKE_CURRENT_BINARY_DIR}/fixtures/work")
set(VMP_PROJECT_DEFAULT "${CMAKE_CURRENT_BINARY_DIR}/fixtures/project")
if(NOT DEFINED VMP_WORK_DIR)
  set(VMP_WORK_DIR "${VMP_WORK_DEFAULT}" CACHE PATH "Corpus work directory")
endif()
if(NOT DEFINED VMP_PROJECT_DIR)
  set(VMP_PROJECT_DIR "${VMP_PROJECT_DEFAULT}" CACHE PATH "Project root directory")
endif()
file(TO_CMAKE_PATH "${VMP_WORK_DIR}" VMP_WORK_PATH)
file(TO_CMAKE_PATH "${VMP_PROJECT_DIR}" VMP_PROJECT_PATH)
file(TO_CMAKE_PATH "${VMP_WORK_DEFAULT}" VMP_WORK_DEFAULT_PATH)
file(TO_CMAKE_PATH "${VMP_PROJECT_DEFAULT}" VMP_PROJECT_DEFAULT_PATH)
if(NOT VMP_WORK_PATH STREQUAL VMP_WORK_DEFAULT_PATH)
  if(NOT IS_DIRECTORY "${VMP_WORK_PATH}")
    message(FATAL_ERROR "VMP_WORK_DIR override is not an existing directory: '${VMP_WORK_PATH}'")
  endif()
  file(GLOB VMP_WORK_ENTRIES "${VMP_WORK_PATH}/*")
  if(NOT VMP_WORK_ENTRIES)
    message(FATAL_ERROR "VMP_WORK_DIR override points at an empty directory: '${VMP_WORK_PATH}'")
  endif()
endif()
if(NOT VMP_PROJECT_PATH STREQUAL VMP_PROJECT_DEFAULT_PATH)
  if(NOT IS_DIRECTORY "${VMP_PROJECT_PATH}")
    message(FATAL_ERROR "VMP_PROJECT_DIR override is not an existing directory: '${VMP_PROJECT_PATH}'")
  endif()
  file(GLOB VMP_PROJECT_ENTRIES "${VMP_PROJECT_PATH}/*")
  if(NOT VMP_PROJECT_ENTRIES)
    message(FATAL_ERROR "VMP_PROJECT_DIR override points at an empty directory: '${VMP_PROJECT_PATH}'")
  endif()
endif()
set(VMP_TESTS_INC "")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
  set(VMP_TESTS_INC "${CMAKE_CURRENT_SOURCE_DIR}/tests")
endif()
set(VMP_SWARM_DIR "${VMP_WORK_PATH}/swarm")
set(VMP_INC
  ${CMAKE_CURRENT_SOURCE_DIR}/core
  ${CMAKE_CURRENT_SOURCE_DIR}/runtime
  ${CMAKE_CURRENT_SOURCE_DIR}/runtime/helpers
  ${CMAKE_CURRENT_SOURCE_DIR}/VMProtect
  ${CMAKE_CURRENT_SOURCE_DIR}/VMProtect/gui
  ${CMAKE_CURRENT_SOURCE_DIR}/VMProtectCon
  ${CMAKE_CURRENT_SOURCE_DIR}/sdk
  ${CMAKE_CURRENT_SOURCE_DIR}/utils
  ${CMAKE_CURRENT_SOURCE_DIR}/third-party
  ${CMAKE_CURRENT_SOURCE_DIR}/third-party/devirt
  ${CMAKE_CURRENT_SOURCE_DIR}/deobfuscate
  ${VMP_TESTS_INC}
  ${VMP_ADDONS}/D01_table_auto
  ${VMP_ADDONS}/D02_lengths
  ${VMP_ADDONS}/D03_cfg
  ${VMP_ADDONS}/D04_ir
  ${VMP_ADDONS}/X01_syscall
  ${VMP_ADDONS}/X02_popfq
  ${VMP_ADDONS}/X03_stack_cleanup
  ${VMP_ADDONS}/X04_stack_align
  ${VMP_ADDONS}/X05_slot0
  ${VMP_ADDONS}/X06_slot1
  ${VMP_ADDONS}/X07_opfetch
  ${VMP_ADDONS}/X08_iretq
  ${VMP_ADDONS}/A01_drcheck
  ${VMP_ADDONS}/A02_antivm
  ${VMP_ADDONS}/V01_roundtrip
  ${VMP_ADDONS}/V02_mode/src
  ${VMP_ADDONS}/V02_mode/tests
  ${VMP_ADDONS}/S19/src
  ${VMP_ADDONS}/S20
)
include_directories(${VMP_INC})
set(VMP_UNITS
  core/core_pipeline.cpp
  core/intel_engine.cpp
  core/intel_tables.cpp
  core/il_compiler.cpp
  core/pe_parser.cpp
  core/pe_protect.cpp
  core/protect_stages.cpp
  addons/S19/src/x86_to_r008.cpp
  addons/S19/src/protected_pe.cpp
  addons/S19/src/deobfuscate.cpp
  core/dwarf_parser.cpp
  core/elf_parser.cpp
  core/macho_parser.cpp
  core/dotnet_file.cpp
  core/mutation.cpp
  core/vm_compiler.cpp
  core/packer.cpp
  core/unpacker_312.cpp
  core/project_config.cpp
  core/language.cpp
  core/resources.cpp
  core/imports.cpp
  core/integrity.cpp
  core/section_rng.cpp
  core/os_layer.cpp
  core/errors.cpp
  core/allocator.cpp
  core/threads.cpp
  runtime/runtime_blobs.cpp
  runtime/anti_debug.cpp
  runtime/runtime_loader.cpp
  runtime/dispatcher.cpp
  runtime/handlers_all.cpp
  runtime/helpers_all.cpp
  runtime/vm_runtime.cpp
  runtime/vm_312.cpp
  runtime/stub_chain_312.cpp
  runtime/shell_ext.cpp
  runtime/x64_layer.cpp
  runtime/vm_sections.cpp
  runtime/markers.cpp
  runtime/vm_entry.cpp
  VMProtect/gui_app.cpp
  VMProtect/gui/settings.cpp
  VMProtect/gui/dialogs.cpp
  VMProtect/gui/ui_model.cpp
  VMProtect/gui/msg_data.cpp
  VMProtect/gui/expectations.cpp
  VMProtect/gui/harness.cpp
  VMProtect/gui/compile_core.cpp
  VMProtect/gui/menu_dispatch.cpp
  VMProtect/gui/n09/n09_evidence.cpp
  VMProtectCon/console_app.cpp
  sdk/vmprotect_sdk.cc
  utils/license_common.cpp
  utils/license_manager.cpp
  utils/crypto_strings.cpp
  utils/utils.cpp
  utils/scripts.cpp
)
option(VMP_BUILD_RECONSTRUCTED_TARGETS "Build the reconstructed 3.12 targets" ON)
if(VMP_BUILD_RECONSTRUCTED_TARGETS)
  add_compile_definitions(VMP_RECONSTRUCTED_MODE=1)
else()
  add_compile_definitions(VMP_RECONSTRUCTED_MODE=0)
endif()
add_library(vmp312 STATIC ${VMP_UNITS})
target_compile_definitions(vmp312 PRIVATE VMP312_NO_MAIN VMP_CONSOLE_SELFTEST)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
enable_testing()
set(VMP_SELFTESTS
  selftest_001_core_pipeline.cpp
  selftest_002_core_structs.cpp
  selftest_003_intel_engine.cpp
  selftest_004_il_compiler.cpp
  selftest_005_pe_parser.cpp
  selftest_006_dotnet.cpp
  selftest_007_mutation.cpp
  selftest_008_vm_compiler.cpp
  selftest_009_packer.cpp
  selftest_010_license.cpp
  selftest_011_crypto_strings.cpp
  selftest_012_anti_debug.cpp
  selftest_013_runtime_loader.cpp
  selftest_014_vm_context.cpp
  selftest_015_dispatcher.cpp
  selftest_016_helpers_smoke.cpp
  selftest_017_gui_app.cpp
  selftest_018_project_config.cpp
  selftest_019_language.cpp
  selftest_020_resources.cpp
  selftest_021_integrity.cpp
  selftest_022_vm_runtime.cpp
  selftest_024_utils.cpp
  selftest_025_shell.cpp
  selftest_026_x64.cpp
  selftest_027_vm_sections.cpp
  selftest_028_markers.cpp
  selftest_029_keygen.cpp
  selftest_030_scripts.cpp
  selftest_031_section_rng.cpp
  selftest_032_vm_entry.cpp
  selftest_033_os_layer.cpp
  selftest_034_errors.cpp
  selftest_035_allocator.cpp
  selftest_036_threads.cpp
  selftest_023_build.cpp
  selftest_038_vmpcon_cli.cpp
  selftest_037_real_fixtures.cpp
  selftest_039_console_app.cpp
  selftest_040_vmpcon_pe.cpp
  selftest_041_evidence_integrity.cpp
  selftest_043_deobfuscate_e2e.cpp
  selftest_044_shim_integrity.cpp
  selftest_045_vmpcon_wording.cpp
  selftest_046_deob_optional.cpp
  selftest_047_vmpcon_args.cpp
  selftest_048_forbidden_literals.cpp
  selftest_049_copyright_consistency.cpp
  selftest_050_gui_settings.cpp
  selftest_051_gui_dialog_models.cpp
  selftest_052_gui_project_roundtrip.cpp
  selftest_053_gui_serial.cpp
  selftest_054_gui_fidelity.cpp
  selftest_055_gui_window_contract.cpp
  selftest_056_gui_screenshots.cpp
  selftest_057_gui_cli_agreement.cpp
  selftest_058_protect_pipeline.cpp
  selftest_059_protect_e2e.cpp
  selftest_060_gui_protection_link.cpp
  selftest_061_gui_compile.cpp
  selftest_062_gui_settings_seed_link.cpp
  selftest_063_menu_dispatch.cpp
  selftest_064_cli_no_transform.cpp
  selftest_065_real_capture_mutation.cpp
  selftest_066_gui_options_live.cpp
  selftest_067_gui_project_input.cpp
  selftest_068_gui_no_input.cpp
  selftest_069_d01.cpp
  selftest_070_d02.cpp
  selftest_071_d03.cpp
  selftest_072_d04.cpp
  selftest_073_x01.cpp
  selftest_074_x02.cpp
  selftest_075_x03.cpp
  selftest_076_x04.cpp
  selftest_077_x05.cpp
  selftest_078_x06.cpp
  selftest_079_x07.cpp
  selftest_080_x08.cpp
  selftest_081_a01.cpp
  selftest_082_a02.cpp
  selftest_083_v01.cpp
  selftest_084_v02_t001.cpp
  selftest_085_v02_t002.cpp
  selftest_086_v02_t003.cpp
  selftest_087_v02_t004.cpp
  selftest_088_v02_t005.cpp
)
file(GLOB VMP_VM_PARTS
  ${CMAKE_CURRENT_SOURCE_DIR}/runtime/handlers/vm_runtime/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/runtime/tails/vm_runtime/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/runtime/helpers/*.cpp ${CMAKE_CURRENT_SOURCE_DIR}/runtime/helpers/vm_runtime/*.cpp
)
set(VMP_FIXTURE_ROOT "${CMAKE_CURRENT_BINARY_DIR}/fixtures" CACHE PATH "Self-materialised fixture cache; no binary fixture is shipped")
set(VMP_XUT_KEY_PATH "${CMAKE_CURRENT_BINARY_DIR}/fixtures/xut_key_slice.bin" CACHE FILEPATH "Self-materialised XUT slice; generated in-test from embedded arrays")
file(TO_CMAKE_PATH "${VMP_FIXTURE_ROOT}" VMP_FIXTURE_PATH)
file(TO_CMAKE_PATH "${VMP_XUT_KEY_PATH}" VMP_XUT_KEY_FILE)
file(MAKE_DIRECTORY "${VMP_FIXTURE_PATH}")
add_executable(vmp_fixture_materialize tests/fixture_materialize.cpp tests/embedded_fixtures.cpp)
add_custom_target(vmp_fixtures ALL
  COMMAND vmp_fixture_materialize "${VMP_FIXTURE_PATH}"
  DEPENDS vmp_fixture_materialize
  COMMENT "materialise embedded fixtures into the build tree")
foreach(t ${VMP_SELFTESTS})
  get_filename_component(n ${t} NAME_WE)
  if(n STREQUAL "selftest_022_vm_runtime")
    add_executable(${n} tests/${t} ${VMP_VM_PARTS}
      ${CMAKE_CURRENT_SOURCE_DIR}/runtime/common/capture_adapter.cpp)
  elseif(n STREQUAL "selftest_029_keygen")
    add_executable(${n} tests/${t} ${CMAKE_CURRENT_SOURCE_DIR}/utils/keygen.cpp)
  elseif(n STREQUAL "selftest_046_deob_optional")
    add_executable(${n} tests/${t}
      ${CMAKE_CURRENT_SOURCE_DIR}/deobfuscate/bytecode_walker.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/deobfuscate/json_util.cpp)
  elseif(n STREQUAL "selftest_069_d01")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/D01_table_auto/table_extract.cpp)
  elseif(n STREQUAL "selftest_070_d02")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/D02_lengths/d02_lengths.cpp)
  elseif(n STREQUAL "selftest_071_d03")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/D03_cfg/cfg.cpp)
  elseif(n STREQUAL "selftest_072_d04")
    add_executable(${n} tests/${t}
      ${VMP_ADDONS}/D04_ir/bytecode_walker.cpp
      ${VMP_ADDONS}/D04_ir/json_util.cpp
      ${VMP_ADDONS}/D04_ir/lifter.cpp
      ${VMP_ADDONS}/D04_ir/table_source.cpp
      ${VMP_ADDONS}/D04_ir/ir.cpp)
  elseif(n STREQUAL "selftest_073_x01")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/X01_syscall/x01_syscall.cpp)
  elseif(n STREQUAL "selftest_074_x02")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/X02_popfq/x64_popfq.cpp)
  elseif(n STREQUAL "selftest_075_x03")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/X03_stack_cleanup/x64_cleanup.cpp)
  elseif(n STREQUAL "selftest_076_x04")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/X04_stack_align/x04_stack_align.cpp)
  elseif(n STREQUAL "selftest_077_x05")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/X05_slot0/x05_decode.cpp)
  elseif(n STREQUAL "selftest_078_x06")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/X06_slot1/x64_slot1.cpp)
  elseif(n STREQUAL "selftest_079_x07")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/X07_opfetch/x64_opfetch.cpp)
  elseif(n STREQUAL "selftest_080_x08")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/X08_iretq/iretq_gate.cpp)
  elseif(n STREQUAL "selftest_081_a01")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/A01_drcheck/dr_check_status.cpp)
  elseif(n STREQUAL "selftest_082_a02")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/A02_antivm/antivm.cpp)
  elseif(n MATCHES "selftest_08[4-8]_v02")
    add_executable(${n} tests/${t} ${VMP_ADDONS}/V02_mode/src/reconstruct.cpp)
  else()
    add_executable(${n} tests/${t})
  endif()
  target_link_libraries(${n} PRIVATE vmp312)
  add_dependencies(${n} vmp_fixtures)
  if(n STREQUAL "selftest_069_d01")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/D01_table_auto)
  elseif(n STREQUAL "selftest_070_d02")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/D02_lengths)
  elseif(n STREQUAL "selftest_071_d03")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/D03_cfg)
  elseif(n STREQUAL "selftest_072_d04")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/D04_ir)
  elseif(n STREQUAL "selftest_073_x01")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/X01_syscall)
  elseif(n STREQUAL "selftest_074_x02")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/X02_popfq)
  elseif(n STREQUAL "selftest_075_x03")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/X03_stack_cleanup)
  elseif(n STREQUAL "selftest_076_x04")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/X04_stack_align)
  elseif(n STREQUAL "selftest_077_x05")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/X05_slot0)
  elseif(n STREQUAL "selftest_078_x06")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/X06_slot1)
  elseif(n STREQUAL "selftest_079_x07")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/X07_opfetch)
  elseif(n STREQUAL "selftest_080_x08")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/X08_iretq)
  elseif(n STREQUAL "selftest_081_a01")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/A01_drcheck)
  elseif(n STREQUAL "selftest_082_a02")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/A02_antivm)
  elseif(n STREQUAL "selftest_083_v01")
    target_include_directories(${n} PRIVATE ${VMP_ADDONS}/V01_roundtrip)
  endif()
  target_compile_definitions(${n} PRIVATE
    VMP_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
    VMP_BUILD_FILE="${CMAKE_CURRENT_SOURCE_DIR}/CMakeLists.txt"
    VMP_FIXTURE_ROOT="${VMP_FIXTURE_PATH}"
    VMP_XUT_KEY_PATH="${VMP_XUT_KEY_FILE}"
    VMP_TEST_EXE="$<TARGET_FILE:${n}>"
    VMP_LIBRARY_FILE="$<TARGET_FILE:vmp312>"
    VMP_VMP_CON_EXE="$<TARGET_FILE:vmpcon>"
    VMP_GUI_FULL_EXE="$<TARGET_FILE:vmp_gui_full>"
    VMP_DEOBFUSCATE_EXE="$<TARGET_FILE:deobfuscate>")
  if(n STREQUAL "selftest_069_d01")
    target_compile_definitions(${n} PRIVATE
      VMP_D01_IMG_A10="${VMP_WORK_PATH}/wave16/oracle_bulk/C2A10/Project1.vmp.exe"
      VMP_D01_MAP_A10="${VMP_WORK_PATH}/wave19/bulk_maps/C2A10__Project1_vmp_exe__0x5286c.json"
      VMP_D01_IMG_A11="${VMP_WORK_PATH}/wave16/oracle_bulk/C2A11/Project1.vmp.exe"
      VMP_D01_MAP_A11="${VMP_WORK_PATH}/wave19/bulk_maps/C2A11__Project1_vmp_exe__0x43508.json"
      VMP_D01_IMG_A13="${VMP_WORK_PATH}/wave16/oracle_bulk/C2A13/Project1.vmp.exe"
      VMP_D01_MAP_A13="${VMP_WORK_PATH}/wave19/bulk_maps/C2A13__Project1_vmp_exe__0x48b44.json"
      VMP_D01_IMG_DUMP="${VMP_WORK_PATH}/image.bin")
  elseif(n STREQUAL "selftest_071_d03")
    target_compile_definitions(${n} PRIVATE VMP_D03_ROOT="${VMP_WORK_PATH}")
  elseif(n STREQUAL "selftest_075_x03" OR n STREQUAL "selftest_078_x06")
    target_compile_definitions(${n} PRIVATE VMP_ROOT_PATH="${VMP_PROJECT_PATH}")
  elseif(n STREQUAL "selftest_077_x05")
    target_compile_definitions(${n} PRIVATE VMP_X05_IMAGE="${VMP_PROJECT_PATH}/VMProtect_Console_x64.exe")
  elseif(n STREQUAL "selftest_082_a02")
    target_compile_definitions(${n} PRIVATE
      VMP_A02_IMAGE="${VMP_WORK_PATH}/image.bin"
      VMP_A02_R012="${VMP_SWARM_DIR}/retrieve/r012_anti_debug/evidence.json")
  elseif(n MATCHES "selftest_08[4-8]_v02")
    target_compile_definitions(${n} PRIVATE
      V02_DRIVER_ON="$<TARGET_FILE:v02_mode_on>"
      V02_DRIVER_OFF="$<TARGET_FILE:v02_mode_off>")
  endif()
  add_test(NAME ${n} COMMAND ${n})
endforeach()
set_tests_properties(
  selftest_066_gui_options_live
  selftest_067_gui_project_input
  selftest_068_gui_no_input
  PROPERTIES RUN_SERIAL TRUE)
add_custom_target(vmp_build_selftest DEPENDS selftest_023_build)
add_executable(vmp_link_probe tests/link_probe.cpp ${CMAKE_CURRENT_SOURCE_DIR}/utils/keygen.cpp)
target_link_libraries(vmp_link_probe PRIVATE vmp312)
add_custom_target(vmp_link_check ALL
  COMMAND vmp_link_probe
  DEPENDS vmp_link_probe
  COMMENT "verify keygen and license objects link together")
endif()
add_executable(deobfuscate
    deobfuscate/main.cpp
    deobfuscate/main_bytecode_walk.cpp
    deobfuscate/main_table_extract.cpp
    deobfuscate/bytecode_walker.cpp
    deobfuscate/json_util.cpp
    deobfuscate/lifter.cpp
    deobfuscate/table_source.cpp
    deobfuscate/table_extract.cpp
    deobfuscate/handlers/n11_registry.cpp
    deobfuscate/v312_tables.cpp
    deobfuscate/v312_lengths.cpp
    deobfuscate/v312_walker.cpp
    deobfuscate/v312_lifter.cpp
    deobfuscate/v312_packets.cpp
    deobfuscate/v312_main.cpp
    core/unpacker_312.cpp
  )
  target_include_directories(deobfuscate PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/deobfuscate)
  target_compile_definitions(deobfuscate PRIVATE VMP_BUILD_ROOT_LABEL="${VMP_BUILD_ROOT_LABEL}" VMP_VERSION_STRING="3.12.0.2903")
add_executable(deobfuscate312
    deobfuscate/main_312_only.cpp
    deobfuscate/v312_main.cpp
    deobfuscate/v312_tables.cpp
    deobfuscate/v312_lengths.cpp
    deobfuscate/v312_walker.cpp
    deobfuscate/v312_lifter.cpp
    deobfuscate/v312_packets.cpp
    deobfuscate/json_util.cpp
    core/unpacker_312.cpp
  )
  target_include_directories(deobfuscate312 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/deobfuscate)
  target_compile_definitions(deobfuscate312 PRIVATE VMP_BUILD_ROOT_LABEL="${VMP_BUILD_ROOT_LABEL}" VMP_VERSION_STRING="3.12.0.2903")
  add_executable(vmpcon VMProtectCon/vmpcon_main.cpp)
  target_link_libraries(vmpcon PRIVATE vmp312)
add_executable(gui_harness VMProtect/gui/harness_main.cpp)
target_link_libraries(gui_harness PRIVATE vmp312)
if(WIN32)
  add_executable(vmp_gui_full WIN32 VMProtect/gui/gui_entry.cpp VMProtect/gui/full_gui.cpp)
  target_link_libraries(vmp_gui_full PRIVATE vmp312 comctl32 comdlg32 user32 gdi32 shell32 ole32)
  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(vmp_gui_full PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Werror>)
  else()
    target_compile_options(vmp_gui_full PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/std:c++17;/W4;/WX>)
  endif()
endif()
if(WIN32 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/VMProtect/gui_shell.cpp")
  enable_language(RC)
  add_executable(vmp_gui_shell WIN32
    VMProtect/gui_shell.cpp
    VMProtect/resource.rc
  )
  target_compile_features(vmp_gui_shell PRIVATE cxx_std_17)
  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(vmp_gui_shell PRIVATE
      $<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Werror>)
  else()
    target_compile_options(vmp_gui_shell PRIVATE
      $<$<COMPILE_LANGUAGE:CXX>:/std:c++17;/W4;/WX>)
  endif()
  target_link_libraries(vmp_gui_shell PRIVATE comctl32 user32 gdi32 shell32)
endif()
add_executable(deobfuscate_auto
  ${VMP_ADDONS}/D01_table_auto/table_extract.cpp
  ${VMP_ADDONS}/D01_table_auto/main_table_extract.cpp
  ${VMP_ADDONS}/D01_table_auto/extract_main.cpp)
target_include_directories(deobfuscate_auto PRIVATE ${VMP_ADDONS}/D01_table_auto)
target_compile_definitions(deobfuscate_auto PRIVATE VMP_BUILD_ROOT_LABEL="${VMP_BUILD_ROOT_LABEL}" VMP_VERSION_STRING="3.12.0.2903")
add_executable(deobfuscate_cfg
  ${VMP_ADDONS}/D03_cfg/cfg.cpp
  ${VMP_ADDONS}/D03_cfg/main.cpp)
target_include_directories(deobfuscate_cfg PRIVATE ${VMP_ADDONS}/D03_cfg)
add_executable(deobfuscate_ir
  ${VMP_ADDONS}/D04_ir/bytecode_walker.cpp
  ${VMP_ADDONS}/D04_ir/json_util.cpp
  ${VMP_ADDONS}/D04_ir/lifter.cpp
  ${VMP_ADDONS}/D04_ir/table_source.cpp
  ${VMP_ADDONS}/D04_ir/ir.cpp
  ${VMP_ADDONS}/D04_ir/main.cpp)
target_include_directories(deobfuscate_ir PRIVATE ${VMP_ADDONS}/D04_ir)
target_compile_definitions(deobfuscate_ir PRIVATE VMP_BUILD_ROOT_LABEL="${VMP_BUILD_ROOT_LABEL}" VMP_VERSION_STRING="3.12.0.2903")
add_executable(v02_mode_on
  ${VMP_ADDONS}/V02_mode/src/driver.cpp
  ${VMP_ADDONS}/V02_mode/src/reconstruct.cpp)
target_include_directories(v02_mode_on PRIVATE ${VMP_ADDONS}/V02_mode/src)
target_compile_definitions(v02_mode_on PRIVATE V02_RECONSTRUCTED_MODE=1)
add_executable(v02_mode_off
  ${VMP_ADDONS}/V02_mode/src/driver.cpp
  ${VMP_ADDONS}/V02_mode/src/reconstruct.cpp)
target_include_directories(v02_mode_off PRIVATE ${VMP_ADDONS}/V02_mode/src)
target_compile_definitions(v02_mode_off PRIVATE V02_RECONSTRUCTED_MODE=0)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
set(VMP_FINAL_INC
  ${VMP_ADDONS}/S03
  ${VMP_ADDONS}/S09
  ${VMP_ADDONS}/S15
  ${VMP_ADDONS}/S18
  ${VMP_ADDONS}/S19/src
  ${VMP_ADDONS}/S20
  ${VMP_ADDONS}/S22
  ${VMP_ADDONS}/S25
  ${VMP_ADDONS}/S31
  ${VMP_ADDONS}/S32
  ${VMP_ADDONS}/S36
  ${VMP_ADDONS}/S38
  ${VMP_ADDONS}/S40
  ${VMP_ADDONS}/S42
  ${VMP_ADDONS}/S41
  ${VMP_ADDONS}/S45
  ${VMP_ADDONS}/S46
  ${VMP_ADDONS}/S47
  ${VMP_ADDONS}/S48
  ${VMP_ADDONS}/S49
  ${VMP_ADDONS}/N03
  ${VMP_ADDONS}/N13
  ${VMP_ADDONS}/N14
  ${VMP_ADDONS}/S19/src
  ${VMP_ADDONS}/S20
)
set(VMP_FINAL_EXTRA
  "selftest_089_s03_table|tests/selftest_089_s03_table.cpp|"
  "selftest_090_s09_xut|tests/selftest_090_s09_xut.cpp|"
  "selftest_091_s15_rsa|addons/S15/s15_verify_driver.cpp|"
  "selftest_092_s18_ir|addons/S18/recount.cpp,addons/D04_ir/ir.cpp|"
  "selftest_093_s19_virtualize|addons/S19/src/deobfuscate.cpp,addons/S19/src/intel_engine.cpp,addons/S19/src/intel_tables.cpp,addons/S19/src/protected_pe.cpp,addons/S19/src/vm_compiler.cpp,addons/S19/src/x86_to_r008.cpp,addons/S19/tests/ctest.cpp|"
  "selftest_094_s20_pack_artifact|addons/S20/pack.cpp,addons/S20/pack_test.cpp|artifact"
  "selftest_095_s20_pack_arbitrary|addons/S20/pack.cpp,addons/S20/pack_test.cpp|arbitrary"
  "selftest_096_s20_pack_failclosed|addons/S20/pack.cpp,addons/S20/pack_test.cpp|fail_closed"
  "selftest_097_s22_cfg|addons/S22/s22_driver.cpp,addons/S22/cfgx.cpp|"
  "selftest_098_s25_contract|tests/selftest_098_s25.cpp|"
  "selftest_099_s31_hwid|addons/S31/hwid_collector.cpp,addons/S31/hwid_selftest.cpp|"
  "selftest_100_s32_activation|addons/S32/activation_client.cpp,addons/S32/s32_test.cpp|"
  "selftest_101_s36_x64|addons/S36/x64_extra.cpp,addons/S36/ctest_x64_extra.cpp|"
  "selftest_102_s38_gap|addons/S38/gap_fill.cpp,addons/S38/s38_ctest.cpp|"
  "selftest_103_s41_license|addons/S41/s41_ext.cpp,addons/S41/s41_vectors.cpp,addons/S41/keygen.cpp,addons/S41/license_common.cpp,addons/S41/license_manager.cpp|"
  "selftest_104_s46_lang|tests/selftest_104_s46_lang.cpp|"
  "selftest_105_s47_errors|addons/S47/errors.cpp,addons/S47/selftest_s47.cpp|"
  "selftest_106_s49_project|addons/S49/s49.cpp,addons/S49/s49_test.cpp|native"
  "selftest_107_s49_recovered|addons/S49/s49.cpp,addons/S49/s49_test.cpp|recovered"
  "selftest_108_s48_inventory|addons/S48/s48_inventory.cpp,addons/S48/s48_ctest.cpp|"
  "selftest_109_s40_exports|addons/S40/ctest_sdk_parity.cpp|"
  "selftest_110_s45_icons|addons/S45/icons_test.cpp|"
  "selftest_111_s44_msvc|tests/selftest_111_s44.cpp|"
  "selftest_112_s42_fidelity|addons/S42/s42_main.cpp,addons/S42/s42_extra.cpp,VMProtect/gui/harness.cpp|${CMAKE_CURRENT_BINARY_DIR}/s42_slot"
  "selftest_113_vmpcon_virtualize|tests/selftest_113_vmpcon_virtualize.cpp|"
  "selftest_114_vmpcon_pack|tests/selftest_114_vmpcon_pack.cpp|"
  "selftest_115_n11_handlers|addons/N11/n11_ctest.cpp,addons/D04_ir/ir.cpp,deobfuscate/handlers/n11_registry.cpp|"
  "selftest_116_n09_evidence|tests/selftest_116_n09.cpp,VMProtect/gui/n09/n09_evidence.cpp|"
  "selftest_117_n03_table|addons/N03/n03_ctest.cpp|"
  "selftest_118_n13_comparands|addons/N13/n13_ctest.cpp|"
  "selftest_119_n14_boundaries|addons/N14/n14_ctest.cpp|"
  "selftest_120_vmp312_project_samples|tests/selftest_120_vmp312_project_samples.cpp,addons/S49/s49.cpp|"
  "selftest_121_vmp312_gui_model|tests/selftest_121_vmp312_gui_model.cpp|"
  "selftest_122_vmp312_theme_settings|tests/selftest_122_vmp312_theme_settings.cpp|"
  "selftest_123_vmp312_unpacker|tests/selftest_123_vmp312_unpacker.cpp|"
  "selftest_124_vmp312_vm_engine|tests/selftest_124_vmp312_vm_engine.cpp|"
  "selftest_125_vmp312_deobfuscate|tests/selftest_125_vmp312_deobfuscate.cpp,deobfuscate/v312_tables.cpp,deobfuscate/v312_lengths.cpp,deobfuscate/v312_walker.cpp,deobfuscate/v312_lifter.cpp,deobfuscate/v312_packets.cpp,deobfuscate/json_util.cpp|"
)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/s42_slot")
add_library(vmp_s20_fixtures STATIC tests/s20_fixtures.cpp tests/s20_fixtures_key.cpp)
foreach(vmp_final_entry IN LISTS VMP_FINAL_EXTRA)
  string(REPLACE "|" ";" vmp_final_parts "${vmp_final_entry}")
  list(GET vmp_final_parts 0 vmp_final_name)
  list(GET vmp_final_parts 1 vmp_final_sources_raw)
  string(REPLACE "," ";" vmp_final_sources "${vmp_final_sources_raw}")
  list(LENGTH vmp_final_parts vmp_final_count)
  if(vmp_final_count GREATER 2)
    list(GET vmp_final_parts 2 vmp_final_args_raw)
    string(REPLACE "," ";" vmp_final_args "${vmp_final_args_raw}")
  else()
    set(vmp_final_args "")
  endif()
  add_executable(${vmp_final_name} ${vmp_final_sources})
  target_link_libraries(${vmp_final_name} PRIVATE vmp312)
  if(vmp_final_name MATCHES "selftest_09[456]_s20_pack")
    target_link_libraries(${vmp_final_name} PRIVATE vmp_s20_fixtures)
  endif()
  target_include_directories(${vmp_final_name} PRIVATE ${VMP_INC} ${VMP_FINAL_INC})
  target_compile_definitions(${vmp_final_name} PRIVATE
    VMP_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
    VMP_WORK_DIR="${VMP_WORK_PATH}"
    VMP_FIXTURE_ROOT="${VMP_FIXTURE_PATH}"
    VMP_VMP_CON_EXE="$<TARGET_FILE:vmpcon>")
  if(vmp_final_name STREQUAL "selftest_100_s32_activation")
    target_link_libraries(${vmp_final_name} PRIVATE ws2_32)
  endif()
  if(vmp_final_name STREQUAL "selftest_097_s22_cfg")
    set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/addons/S22/cfgx.cpp PROPERTIES COMPILE_DEFINITIONS "main=cfgx_main")
  endif()
  add_dependencies(${vmp_final_name} vmp_fixtures)
  if(vmp_final_args)
    add_test(NAME ${vmp_final_name} COMMAND ${vmp_final_name} ${vmp_final_args})
  else()
    add_test(NAME ${vmp_final_name} COMMAND ${vmp_final_name})
  endif()
endforeach()
target_compile_definitions(selftest_125_vmp312_deobfuscate PRIVATE
  VMP_DEOBFUSCATE_EXE="$<TARGET_FILE:deobfuscate>"
  VMP_DEOBFUSCATE312_EXE="$<TARGET_FILE:deobfuscate312>")
add_dependencies(selftest_125_vmp312_deobfuscate deobfuscate deobfuscate312)
endif()
file(GLOB VMP_N09_BODIES "${CMAKE_CURRENT_SOURCE_DIR}/VMProtect/gui/n09/exported/*.cpp")
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_custom_target(vmp_gui_n09_syntax
    COMMAND "${CMAKE_CXX_COMPILER}" -m32 -std=c++17 -Wall -Wextra -Werror -pedantic -Wno-attributes -Wno-parentheses -Wno-sign-compare -Wno-unused-parameter -Wno-uninitialized -Wno-unused-but-set-variable -fsyntax-only -include "${CMAKE_CURRENT_SOURCE_DIR}/VMProtect/gui/n09/n09_common.hpp" ${VMP_N09_BODIES}
    COMMENT "syntax-verify exported gui function evidence"
    VERBATIM)
  add_dependencies(vmp312 vmp_gui_n09_syntax)
endif()
option(VMP312_QT_GUI "Build the reconstructed Qt 5.6 Widgets GUI under VMProtectQt via qmake and nmake" OFF)
set(VMP312_QT_QMAKE "" CACHE FILEPATH "qmake.exe of a Qt 5.6 msvc kit; falls back to QTDIR/bin/qmake.exe")
set(VMP312_QT_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/VMProtectQt-build" CACHE PATH "Shadow build directory for the Qt GUI")
if(VMP312_QT_GUI)
  if(NOT VMP312_QT_QMAKE AND DEFINED ENV{QTDIR})
    set(VMP312_QT_QMAKE "$ENV{QTDIR}/bin/qmake.exe")
  endif()
  if(NOT VMP312_QT_QMAKE OR NOT EXISTS "${VMP312_QT_QMAKE}")
    message(FATAL_ERROR "VMP312_QT_GUI=ON requires VMP312_QT_QMAKE or QTDIR pointing at a Qt 5.6 msvc kit with bin/qmake.exe")
  endif()
  file(TO_CMAKE_PATH "${VMP312_QT_QMAKE}" VMP312_QT_QMAKE_NATIVE)
  add_custom_target(vmp_qt_gui ALL
    COMMAND "${CMAKE_COMMAND}" -E env "VMP312_QT_QMAKE=${VMP312_QT_QMAKE_NATIVE}" "VMP312_QT_BUILD=${VMP312_QT_BUILD_DIR}"
            "${CMAKE_CURRENT_SOURCE_DIR}/VMProtectQt/build_qt_gui.cmd"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    COMMENT "build VMProtectQt with qmake and nmake"
    VERBATIM)
endif()
