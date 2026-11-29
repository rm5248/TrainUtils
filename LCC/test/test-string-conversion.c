/* SPDX-License-Identifier: GPL-2.0 */
#include <string.h>

#include "lcc-common.h"

static int eventid_to_string(){
    uint64_t event_id = 0x010203010203aabb;
    char buffer[32];
    const char* expected = "01.02.03.01.02.03.AA.BB";

    if(lcc_event_id_to_dotted_format(event_id, buffer, sizeof(buffer))){
        return 1;
    }

    if(strcmp(buffer, expected)){
        return 1;
    }

    return 0;
}

static int string_to_eventid(){
    const uint64_t event_id_expected = 0x010203010203aabb;
    const char* id_string = "01.02.03.01.02.03.AA.BB";
    uint64_t event_id;

    if(lcc_dotted_format_to_event_id(id_string, &event_id)){
        return 1;
    }

    if(event_id != event_id_expected){
        return 1;
    }

    return 0;
}

static int string_to_eventid2(){
    const uint64_t event_id_expected = 0x0101020000FF0008;
    const char* id_string = "01.01.02.00.00.FF.00.08";
    uint64_t event_id;

    if(lcc_dotted_format_to_event_id(id_string, &event_id)){
        return 1;
    }

    if(event_id != event_id_expected){
        return 1;
    }

    return 0;
}

int main(int argc, char** argv){
    if(argc < 2) return 1;

    if(strcmp(argv[1], "convert-eventid-to-string") == 0){
        return eventid_to_string();
    }else if(strcmp(argv[1], "convert-string-to-eventid") == 0){
        return string_to_eventid();
    }else if(strcmp(argv[1], "convert-string-to-eventid2") == 0){
        return string_to_eventid2();
    }

    return 1;
}
