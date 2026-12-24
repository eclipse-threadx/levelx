cmake_minimum_required(VERSION 3.13 FATAL_ERROR)
cmake_policy(SET CMP0057 NEW)

project(regression_test LANGUAGES C)

set(SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/../../regression)

set(regression_test_cases
    ${SOURCE_DIR}/levelx_nand_ecc_test.c
    ${SOURCE_DIR}/levelx_nand_flash_test.c
    ${SOURCE_DIR}/levelx_nand_free_block_erase_test.c
    ${SOURCE_DIR}/levelx_nand_power_loss_test.c
    ${SOURCE_DIR}/levelx_nor_filex_remount_test.c
    ${SOURCE_DIR}/levelx_nor_flash_test.c
    ${SOURCE_DIR}/levelx_nor_flash_test_cache.c)

foreach(test_case ${regression_test_cases} ${regression_test_cases_exfat})
  get_filename_component(test_name ${test_case} NAME_WE)
  add_executable(${test_name} ${test_case})
  target_link_libraries(${test_name} PRIVATE azrtos::filex)
  target_link_libraries(${test_name} PRIVATE azrtos::levelx)
  target_compile_definitions(${test_name} PRIVATE BATCH_TEST)
  add_test(${CMAKE_BUILD_TYPE}::${test_name} ${test_name})
endforeach()

add_executable(levelx_nand_alignment_test
    ${SOURCE_DIR}/levelx_nand_alignment_test.c
    ${CMAKE_CURRENT_LIST_DIR}/../../../common/src/lx_nand_flash_memory_initialize.c)
target_include_directories(levelx_nand_alignment_test PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/../../../common/inc)
target_compile_definitions(levelx_nand_alignment_test PRIVATE LX_STANDALONE_ENABLE)
add_test(${CMAKE_BUILD_TYPE}::levelx_nand_alignment_test levelx_nand_alignment_test)

add_executable(levelx_nor_reclaim_failure_test
               ${SOURCE_DIR}/levelx_nor_reclaim_failure_test.c)
target_link_libraries(levelx_nor_reclaim_failure_test PRIVATE azrtos::levelx)
add_test(${CMAKE_BUILD_TYPE}::levelx_nor_reclaim_failure_test
         levelx_nor_reclaim_failure_test)

add_executable(levelx_nand_metadata_geometry_test
               ${SOURCE_DIR}/levelx_nand_metadata_geometry_test.c)
target_link_libraries(levelx_nand_metadata_geometry_test PRIVATE azrtos::levelx)
add_test(${CMAKE_BUILD_TYPE}::levelx_nand_metadata_geometry_test
         levelx_nand_metadata_geometry_test)

add_executable(levelx_nand_spare_length_test
               ${SOURCE_DIR}/levelx_nand_spare_length_test.c)
target_link_libraries(levelx_nand_spare_length_test PRIVATE azrtos::levelx)
add_test(${CMAKE_BUILD_TYPE}::levelx_nand_spare_length_test
         levelx_nand_spare_length_test)

add_executable(levelx_flash_open_list_test
               ${SOURCE_DIR}/levelx_flash_open_list_test.c)
target_link_libraries(levelx_flash_open_list_test PRIVATE azrtos::levelx)
add_test(${CMAKE_BUILD_TYPE}::levelx_flash_open_list_test
         levelx_flash_open_list_test)
