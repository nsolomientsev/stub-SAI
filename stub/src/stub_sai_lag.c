#include "sai.h"
#include "stub_sai.h"

#undef  __MODULE__
#define __MODULE__ SAI_LAG

sai_status_t stub_create_lag(_Out_ sai_object_id_t* lag_id, _In_ uint32_t attr_count, _In_ sai_attribute_t *attr_list) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}

/*
    \brief Remove LAG
    \param[in] lag_id LAG id
    \return Success: SAI_STATUS_SUCCESS
            Failure: Failure status code on error
*/
sai_status_t stub_remove_lag(_In_ sai_object_id_t  lag_id) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}

/*
    \brief Set LAG Attribute
    \param[in] lag_id LAG id
    \param[in] attr Structure containing ID and value to be set
    \return Success: SAI_STATUS_SUCCESS
            Failure: Failure status code on error
*/
sai_status_t stub_set_lag_attribute(_In_ sai_object_id_t  lag_id, _In_ const sai_attribute_t *attr) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}

/*
    \brief Get LAG Attribute
    \param[in] lag_id LAG id
    \param[in] attr_count Number of attributes to be get
    \param[in,out] attr_list List of structures containing ID and value to be get
    \return Success: SAI_STATUS_SUCCESS
            Failure: Failure status code on error
*/

sai_status_t stub_get_lag_attribute(_In_ sai_object_id_t lag_id, _In_ uint32_t attr_count, _Inout_ sai_attribute_t *attr_list) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}

sai_status_t stub_create_lag_member(_Out_ sai_object_id_t* lag_member_id, _In_ uint32_t attr_count, _In_ sai_attribute_t *attr_list) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}

/*
    \brief Remove LAG Member
    \param[in] lag_member_id LAG Member id
    \return Success: SAI_STATUS_SUCCESS
            Failure: Failure status code on error
*/
sai_status_t stub_remove_lag_member(_In_ sai_object_id_t  lag_member_id) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


/*
    \brief Set LAG Member Attribute
    \param[in] lag_member_id LAG Member id
    \param[in] attr Structure containing ID and value to be set
    \return Success: SAI_STATUS_SUCCESS
            Failure: Failure status code on error
*/
sai_status_t stub_set_lag_member_attribute(_In_ sai_object_id_t  lag_member_id, _In_ const sai_attribute_t *attr) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}

/*
    \brief Get LAG Member Attribute
    \param[in] lag_member_id LAG Member id
    \param[in] attr_count Number of attributes to be get
    \param[in,out] attr_list List of structures containing ID and value to be get
    \return Success: SAI_STATUS_SUCCESS
            Failure: Failure status code on error
*/

sai_status_t stub_get_lag_member_attribute(_In_ sai_object_id_t lag_member_id, _In_ uint32_t attr_count, _Inout_ sai_attribute_t *attr_list) {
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

