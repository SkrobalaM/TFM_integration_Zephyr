add_library(tfm_app_rot_partition_s_ns_service STATIC)

target_include_directories(tfm_app_rot_partition_s_ns_service
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    PRIVATE
        ${CMAKE_BINARY_DIR}/generated/secure_fw/partitions/s_ns_service
)
target_include_directories(tfm_partitions
    INTERFACE
        ${CMAKE_BINARY_DIR}/generated/secure_fw/partitions/s_ns_service
)

target_sources(tfm_app_rot_partition_s_ns_service
    PRIVATE
        tfm_s_ns_service.c
        ${CMAKE_BINARY_DIR}/generated/secure_fw/partitions/s_ns_service/auto_generated/intermedia_tfm_s_ns_service.c
)
target_sources(tfm_partitions
    INTERFACE
        ${CMAKE_BINARY_DIR}/generated/secure_fw/partitions/s_ns_service/auto_generated/load_info_tfm_s_ns_service.c
)

target_link_libraries(tfm_app_rot_partition_s_ns_service
    PRIVATE
        platform_s
        tfm_sprt
        tfm_config
)

target_link_libraries(tfm_spm
    PRIVATE
        tfm_app_rot_partition_s_ns_service
)

target_link_libraries(tfm_partitions
    INTERFACE
        tfm_app_rot_partition_s_ns_service
)

target_compile_definitions(tfm_config
    INTERFACE
        TFM_PARTITION_S_NS_SERVICE
)
