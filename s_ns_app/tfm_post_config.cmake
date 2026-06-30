# Append a custom out-of-tree partition
list(APPEND TFM_EXTRA_MANIFEST_LIST_FILES
     "${CMAKE_CURRENT_LIST_DIR}/secure_partition/manifest_list.yaml")
list(APPEND TFM_EXTRA_PARTITION_PATHS
     "${CMAKE_CURRENT_LIST_DIR}/secure_partition")

set(TFM_EXTRA_MANIFEST_LIST_FILES "${TFM_EXTRA_MANIFEST_LIST_FILES}"
    CACHE PATH "Extra TF-M manifest list files" FORCE)
set(TFM_EXTRA_PARTITION_PATHS "${TFM_EXTRA_PARTITION_PATHS}"
    CACHE PATH "Extra TF-M partition paths" FORCE)
