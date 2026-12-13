# SPDX-License-Identifier: MIT
#
# Builds the stock nice!view widget sources straight from the ZMK tree, so upstream
# changes are picked up automatically. Only widgets/status.c is patched (status.c.patch).
# If upstream changes status.c in a way that conflicts with the patch, the build stops
# with an error instead of silently producing a broken screen.

if(CONFIG_ZMK_DISPLAY AND CONFIG_NICE_VIEW_CUSTOM_WIDGET_STATUS)
  set(NICE_VIEW_DIR ${APPLICATION_SOURCE_DIR}/boards/shields/nice_view)
  if(NOT EXISTS ${NICE_VIEW_DIR}/widgets/status.c)
    message(FATAL_ERROR "nice_view_custom: stock nice_view shield not found at ${NICE_VIEW_DIR}")
  endif()

  zephyr_library_include_directories(${APPLICATION_SOURCE_DIR}/include ${NICE_VIEW_DIR}/widgets)
  zephyr_library_sources(
    custom_status_screen.c
    ${NICE_VIEW_DIR}/widgets/bolt.c
    ${NICE_VIEW_DIR}/widgets/util.c
  )

  if(NOT CONFIG_ZMK_SPLIT OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
    set(patch_file ${CMAKE_CURRENT_LIST_DIR}/status.c.patch)
    set(work_dir ${CMAKE_CURRENT_BINARY_DIR}/nice_view_custom_patch)
    set(patched_file ${CMAKE_CURRENT_BINARY_DIR}/nice_view_custom_status.c)

    # Re-run CMake when the upstream file or the patch changes
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
      ${NICE_VIEW_DIR}/widgets/status.c ${patch_file})

    file(REMOVE_RECURSE ${work_dir})
    file(MAKE_DIRECTORY ${work_dir})
    file(COPY ${NICE_VIEW_DIR}/widgets/status.c DESTINATION ${work_dir})

    find_package(Git QUIET REQUIRED)
    # GIT_CEILING_DIRECTORIES keeps git from treating an enclosing repository as the
    # target, so `git apply` behaves like plain `patch` in work_dir.
    execute_process(
      COMMAND ${CMAKE_COMMAND} -E env GIT_CEILING_DIRECTORIES=${CMAKE_CURRENT_BINARY_DIR}
              ${GIT_EXECUTABLE} apply --whitespace=nowarn ${patch_file}
      WORKING_DIRECTORY ${work_dir}
      RESULT_VARIABLE patch_result
      OUTPUT_VARIABLE patch_output
      ERROR_VARIABLE patch_output
    )
    if(NOT patch_result EQUAL 0)
      message(FATAL_ERROR
        "nice_view_custom: status.c.patch no longer applies to the stock nice_view status.c.\n"
        "Upstream (${NICE_VIEW_DIR}/widgets/status.c) has changed, update the patch.\n"
        "${patch_output}")
    endif()

    configure_file(${work_dir}/status.c ${patched_file} COPYONLY)
    zephyr_library_sources(${patched_file})
  else()
    zephyr_library_sources(
      ${NICE_VIEW_DIR}/widgets/art.c
      ${NICE_VIEW_DIR}/widgets/peripheral_status.c
    )
  endif()
endif()
