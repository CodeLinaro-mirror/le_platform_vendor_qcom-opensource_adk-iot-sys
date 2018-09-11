target_sources(${PROJECT_LIBNAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/controller.h
    ${CMAKE_CURRENT_SOURCE_DIR}/controller.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/system_settings_listener.h
    ${CMAKE_CURRENT_SOURCE_DIR}/system_settings_handler.h
    ${CMAKE_CURRENT_SOURCE_DIR}/system_settings_handler.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/network_settings_listener.h
    ${CMAKE_CURRENT_SOURCE_DIR}/network_settings_handler.h
    ${CMAKE_CURRENT_SOURCE_DIR}/network_settings_handler.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/bluetooth_settings_listener.h
    ${CMAKE_CURRENT_SOURCE_DIR}/bluetooth_settings_handler.h
    ${CMAKE_CURRENT_SOURCE_DIR}/bluetooth_settings_handler.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/voiceui_settings_listener.h
    ${CMAKE_CURRENT_SOURCE_DIR}/voiceui_settings_handler.h
    ${CMAKE_CURRENT_SOURCE_DIR}/voiceui_settings_handler.cc
)
