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
    sai_object_id_t           vr_oid;
    sai_attribute_t           attrs[2];
    sai_switch_notification_t notifications;
    sai_object_id_t           port_list[64];

    if (!(status = sai_api_initialize(0, &test_services))) {
        STUB_LOG_ERR("Failed to initialize the API: %s", sai_str_status(status));
    }
    if (!(status = sai_api_query(SAI_API_SWITCH, (void**)&switch_api))) {
        STUB_LOG_ERR("Could not query switch API: %s", sai_str_status(status));
    }
    if (!(status = switch_api->initialize_switch(0, "HW_ID", 0, &notifications))) {
        STUB_LOG_ERR("Could not initialize switch SDK: %s", sai_str_status(status));
    }
    attrs[0].id = SAI_SWITCH_ATTR_PORT_LIST;
    attrs[0].value.objlist.list = port_list;
    attrs[0].value.objlist.count = 64;
    if (!(status = switch_api->get_switch_attribute(1, attrs))) {
        STUB_LOG_ERR("Could not get switch attribute: %s", sai_str_status(status));
    }
    for (uint32_t ii = 0; ii < attrs[0].value.objlist.count; ii++) {
        printf("Port #%d OID: 0x%lX\n", ii, attrs[0].value.objlist.list[ii]);
    }
    switch_api->shutdown_switch(0);
    status = sai_api_uninitialize();

    return 0;
}
