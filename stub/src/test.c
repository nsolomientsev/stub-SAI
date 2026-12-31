#include <stdio.h>
#include "sai.h"
#include "stub_sai.h"


const char* test_profile_get_value(
    _In_ sai_switch_profile_id_t profile_id,
    _In_ const char* variable)
{
    return 0;
}

int test_profile_get_next_value(
    _In_ sai_switch_profile_id_t profile_id,
    _Out_ const char** variable,
    _Out_ const char** value)
{
    return -1;
}

const service_method_table_t test_services = {
    test_profile_get_value,
    test_profile_get_next_value
};

int main()
{
    sai_status_t              status;
    sai_switch_api_t         *switch_api;
    sai_lag_api_t            *lag_api;
    sai_object_id_t           vr_oid;
    sai_attribute_t           attrs[2];
    sai_switch_notification_t notifications;
    sai_object_id_t           port_list[64];
    sai_object_id_t           lag_oid;
    STUB_LOG_ENTER();
    STUB_LOG_INF("Started test\n");
    if ((status = sai_api_initialize(0, &test_services)) != SAI_STATUS_SUCCESS) {
        STUB_LOG_ERR("Failed to initialize the API: %s\n", sai_str_status(status));
        return 1;
    }
    if ((status = sai_api_query(SAI_API_SWITCH, (void**)&switch_api)) != SAI_STATUS_SUCCESS) {
        STUB_LOG_ERR("Could not query switch API: %s\n", sai_str_status(status));
        return 1;
    }
    if ((status = sai_api_query(SAI_API_LAG, (void**)&lag_api)) != SAI_STATUS_SUCCESS) {
        STUB_LOG_ERR("Could not query LAG API: %s\n", sai_str_status(status));
        return 1;
    }
    if ((status = lag_api->create_lag(&lag_oid, 0, NULL)) != SAI_STATUS_SUCCESS) {
        STUB_LOG_ERR("Could not create a lag: %s\n", sai_str_status(status));
        return 1;
    }
    if ((status = switch_api->initialize_switch(0, "HW_ID", 0, &notifications)) != SAI_STATUS_SUCCESS) {
        STUB_LOG_ERR("Could not initialize switch SDK: %s\n", sai_str_status(status));
        return 1;
    }
    attrs[0].id = SAI_SWITCH_ATTR_PORT_LIST;
    attrs[0].value.objlist.list = port_list;
    attrs[0].value.objlist.count = 64;
    if ((status = switch_api->get_switch_attribute(1, attrs)) != SAI_STATUS_SUCCESS) {
        STUB_LOG_ERR("Could not get switch attribute: %s\n", sai_str_status(status));
        return 1;
    }
    for (uint32_t ii = 0; ii < attrs[0].value.objlist.count; ii++) {
        printf("Port #%d OID: 0x%lX\n", ii, attrs[0].value.objlist.list[ii]);
    }
    switch_api->shutdown_switch(0);
    status = sai_api_uninitialize();
    STUB_LOG_INF("Ended test, uninitialized API\n");
    STUB_LOG_EXIT();

    return 0;
}
