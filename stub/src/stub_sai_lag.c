#include "sai.h"
#include "stub_sai.h"

#undef  __MODULE__
#define __MODULE__ SAI_LAG

static stub_lags_db_t __lags = {.count=0, .list=NULL};


static uint32_t get_unique_oid() {
    /*
    Get unique ID each function call
    */
    static uint32_t unique_oid = 1;
    return unique_oid++;
}


stub_lag_t *find_lag(sai_object_id_t lag_id, uint32_t *db_index) {
    for (uint32_t i = 0; i < __lags.count; i++) {
        if (__lags.list[i].id == lag_id) {
            *db_index = i;
            return &__lags.list[i];
        }
    }
    return NULL;
}

stub_lag_member_t *find_lag_member(_In_ sai_object_id_t lag_member_id, _Out_ stub_lag_t **lag, _Out_ uint32_t *db_index) {
    stub_lag_t *lag_tmp = NULL;
    for (uint32_t i = 0; i < __lags.count; i++) {
        lag_tmp = &__lags.list[i];
        for (uint32_t j = 0; j < lag_tmp->members.count; j++) {
            if (lag_tmp->members.list[j].id == lag_member_id) {
                *lag = lag_tmp;
                *db_index = j;
                return &lag_tmp->members.list[j];
            }
        }
    }
    return NULL;
}


sai_status_t stub_create_lag(_Out_ sai_object_id_t* lag_id, _In_ uint32_t attr_count, _In_ sai_attribute_t *attr_list) {
    sai_object_id_t standartized_obj_id;  // ID contains both identification u32 data and the type identifier
    sai_status_t status;
    if (__lags.count >= MAX_LAGS_ALLOWED) {
        return SAI_STATUS_NO_MEMORY;
    }
    if (SAI_STATUS_SUCCESS == (status = stub_create_object(SAI_OBJECT_TYPE_LAG, get_unique_oid(), &standartized_obj_id))) {
        *lag_id = standartized_obj_id;
        
        // update db
        __lags.count++;
        stub_lag_t *lag = &__lags.list[__lags.count];
        lag->id = standartized_obj_id;
        lag->members.count = 0;
    }

    return status;
}


sai_status_t stub_remove_lag(_In_ sai_object_id_t  lag_id) {
    uint32_t lag_db_index;
    stub_lag_t *lag;
    if (NULL == (lag = find_lag(lag_id, &lag_db_index))) {
        return SAI_STATUS_ITEM_NOT_FOUND;
    }
    uint32_t last_index = __lags.count - 1;
    memmove(lag, &__lags.list[max(lag_db_index + 1, last_index)], last_index - lag_db_index);
    __lags.count--;
    return SAI_STATUS_SUCCESS;
}

sai_status_t stub_create_lag_member(
    _Out_ sai_object_id_t* lag_member_id, 
    _In_ uint32_t attr_count, 
    _In_ sai_attribute_t *attr_list
) {
    stub_lag_member_t lag_member = {.id=0, .lag_id=0, .port_id=0};
    for (uint32_t i = 0; i < attr_count; i++) {
        sai_attribute_t *attr = &attr_list[i];
        switch (attr->id) {
            case SAI_LAG_MEMBER_ATTR_LAG_ID:
                lag_member.lag_id = attr->value.oid;
                break;
            case SAI_LAG_MEMBER_ATTR_PORT_ID:
                lag_member.port_id = attr->value.oid;
                break;
            case SAI_LAG_MEMBER_ATTR_EGRESS_DISABLE:
                return SAI_STATUS_ATTR_NOT_IMPLEMENTED_0;
            case SAI_LAG_MEMBER_ATTR_INGRESS_DISABLE:
                return SAI_STATUS_ATTR_NOT_IMPLEMENTED_0;
            case SAI_LAG_MEMBER_ATTR_CUSTOM_RANGE_BASE:
                return SAI_STATUS_ATTR_NOT_IMPLEMENTED_0;
            default:
                return SAI_STATUS_UNKNOWN_ATTRIBUTE_0;
        }
    }
    if (!lag_member.lag_id || !lag_member.port_id) {
        return SAI_STATUS_MANDATORY_ATTRIBUTE_MISSING;
    }
    if (SAI_STATUS_SUCCESS != stub_create_object(SAI_OBJECT_TYPE_LAG_MEMBER, get_unique_oid(), &lag_member.id)) {
        return SAI_STATUS_FAILURE;
    }
    uint32_t unused_lag_db_index;
    stub_lag_t *lag;
    if (NULL == (lag = find_lag(lag_member.lag_id, &unused_lag_db_index))) {
        return SAI_STATUS_ITEM_NOT_FOUND;
    }

    if (lag->members.count >= MAX_LAG_MEMBERS_ALLOWED) {
        return SAI_STATUS_NO_MEMORY;
    }

    memcpy(&(lag->members.list[lag->members.count++]), &lag_member, sizeof(lag_member));
    *lag_member_id = lag_member.id;
    return SAI_STATUS_SUCCESS;
}


sai_status_t stub_remove_lag_member(_In_ sai_object_id_t  lag_member_id) {
    stub_lag_t *lag;
    stub_lag_member_t *lag_member;
    uint32_t db_index;
    if (NULL == (lag_member = find_lag_member(lag_member_id, &lag, &db_index))) {
        return SAI_STATUS_ITEM_NOT_FOUND;
    }
    uint32_t last_index = lag->members.count - 1;
    memmove(lag_member, &(lag->members.list[max(db_index + 1, last_index)]), last_index - db_index);
    lag->members.count--;
    return SAI_STATUS_SUCCESS;
}



sai_status_t stub_set_lag_attribute(_In_ sai_object_id_t  lag_id, _In_ const sai_attribute_t *attr) {
    return SAI_STATUS_NOT_IMPLEMENTED;
}


sai_status_t stub_get_lag_attribute(_In_ sai_object_id_t lag_id, _In_ uint32_t attr_count, _Inout_ sai_attribute_t *attr_list) {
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

