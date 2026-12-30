#include "sai.h"
#include "stub_sai.h"

#undef  __MODULE__
#define __MODULE__ SAI_LAG

sai_status_t stub_create_lag(_Out_ sai_object_id_t* lag_id, _In_ uint32_t attr_count, _In_ sai_attribute_t *attr_list) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


sai_status_t stub_remove_lag(_In_ sai_object_id_t  lag_id) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


sai_status_t stub_set_lag_attribute(_In_ sai_object_id_t  lag_id, _In_ const sai_attribute_t *attr) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


sai_status_t stub_get_lag_attribute(_In_ sai_object_id_t lag_id, _In_ uint32_t attr_count, _Inout_ sai_attribute_t *attr_list) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


sai_status_t stub_create_lag_member(
    _Out_ sai_object_id_t* lag_member_id, 
    _In_ uint32_t attr_count, 
    _In_ sai_attribute_t *attr_list
) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


sai_status_t stub_remove_lag_member(_In_ sai_object_id_t  lag_member_id) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


sai_status_t stub_set_lag_member_attribute(_In_ sai_object_id_t  lag_member_id, _In_ const sai_attribute_t *attr) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


sai_status_t stub_get_lag_member_attribute(
    _In_ sai_object_id_t lag_member_id, 
    _In_ uint32_t attr_count, 
    _Inout_ sai_attribute_t *attr_list
) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


const sai_lag_api_t lag_api = {
    stub_create_lag,
    stub_remove_lag,
    stub_set_lag_attribute,
    stub_get_lag_attribute,
    stub_create_lag_member,
    stub_remove_lag_member,
    stub_set_lag_member_attribute,
    stub_get_lag_member_attribute
};

