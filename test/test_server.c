#include "src/server/c/mock_server_handler.h"
#include "../src/server/c/server.h"

#include <stdlib.h>
#include "unity.h"

// I want to know that the ordering of the errors is correct. Specifically,
// if we mock one of the functions, say listen(), to fail, do we correctly
// print a failure message and free all of the associated memory?


void test_server_with_tcp_failure_logs_and_cleans_up(void) {
    int retval;
    run_server_with_tcp_IgnoreAndReturn(-1);

    retval = run_server(TCP, "8000");

    //We can still verify whatever things we normally would after
    TEST_ASSERT_EQUAL(EXIT_FAILURE, retval);
}