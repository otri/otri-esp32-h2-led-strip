idf_component_register(SRCS "app_main.cpp" "app_driver.cpp"
                       PRIV_INCLUDE_DIRS "." "${ESP_MATTER_PATH}/examples/common/utils" "${ESP_MATTER_DEVICE_PATH}" "${ESP_MATTER_PATH}/device_hal/device/include" "${PROJECT_DIR}/components/led_driver/include"
                       REQUIRES led_strip driver esp_matter esp_matter_console app_reset)

if (CONFIG_ENABLE_SET_CERT_DECLARATION_API)
    target_add_binary_data(${COMPONENT_TARGET} "certification_declaration/certification_declaration.der" BINARY)
endif()

target_compile_options(${COMPONENT_LIB} PRIVATE "-DCHIP_HAVE_CONFIG_H")
