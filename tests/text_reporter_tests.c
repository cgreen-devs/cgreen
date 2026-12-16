#include <cgreen/breadcrumb.h>
#include <cgreen/cgreen.h>
#include <cgreen/messaging.h>

#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
using namespace cgreen;
#endif


#include <cgreen/text_reporter.h>
#include "src/text_reporter_internal.h"



static const int line=666;
static char *output = NULL;

static void clear_output(void)
{
    if (NULL != output) {
        free(output);
    }

    output = (char*)malloc(1);
    *output = '\0';
}

static char *concat(char *output, char *buffer) {
    output = (char *) realloc(output, strlen(output)+strlen(buffer)+1);
    strcat(output, buffer);
    return output;
}

static int mocked_vprinter(const char *format, va_list ap) {
    char buffer[10000];

    vsnprintf(buffer, sizeof(buffer), format, ap);

    output = concat(output, buffer);
    return strlen(output);
}

static int mocked_printer(const char *format, ...) {
   int result = 0;

   va_list ap;
   va_start(ap, format);
   result = mocked_vprinter(format, ap);
   va_end(ap);

   return result;
}

static TestReporter *reporter;


static void text_reporter_tests_setup(void) {
    reporter = create_text_reporter();

    // We can not use setup_reporting() since we are running
    // inside a test suite which needs the real reporting
    // So we'll have to set up the messaging explicitly
    reporter->ipc = start_cgreen_messaging(666);

    clear_output();
    set_text_reporter_printer(reporter, mocked_printer);
    set_text_reporter_vprinter(reporter, mocked_vprinter);
}

static void text_reporter_tests_teardown(void) {
    reporter->destroy(reporter);

    // bad mojo when running tests in same process, as destroy_reporter
    // also sets context.reporter = NULL, thus breaking the next test
    // to run
    if (output != NULL) {
        free(output);
        // need to set output to NULL to avoid second free in
        // subsequent call to setup_*_reporter_tests->clear_output when
        // running tests in same process
        output = NULL;
    }
}


Describe(TextReporter);
BeforeEach(TextReporter) {
    text_reporter_tests_setup();
}
AfterEach(TextReporter) {
    text_reporter_tests_teardown();
}

Ensure(TextReporter, will_report_beginning_and_end_of_suites) {
    reporter->start_suite(reporter, "suite_name", 2);
    reporter->finish_suite(reporter, "filename", line);
    assert_that(output, begins_with_string("Running \"suite_name\" (2 tests)"));
    assert_that(output, contains_string("Completed \"suite_name\""));
}


Ensure(TextReporter, will_report_passed_for_test_with_one_pass_on_completion) {
    reporter->start_suite(reporter, "suite_name", 15);
    reporter->start_test(reporter, "test_name");

    (*reporter->assert_true)(reporter, "file", 2, true, "");

    // Must indicate test case completion before calling finish_test()
    send_reporter_completion_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);
    reporter->finish_suite(reporter, "filename", line);

    assert_that(output, contains_string("Completed \"suite_name\": 1 pass"));
}

Ensure(TextReporter, will_report_no_asserts_for_suites_with_no_asserts) {
    reporter->start_suite(reporter, "suite_name", 15);
    reporter->start_test(reporter, "test_name");

    // Must indicate test case completion before calling finish_test()
    send_reporter_completion_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);
    reporter->finish_suite(reporter, "filename", line);

    assert_that(output, contains_string("Completed \"suite_name\": No assertions"));
}


Ensure(TextReporter, will_report_failed_once_for_each_fail) {
    va_list arguments;

    reporter->start_test(reporter, "test_name");

    reporter->failures++;   // Simulating a failed assert
    memset(&arguments, 0, sizeof(va_list));
    reporter->show_fail(reporter, "file", 2, "test_name", arguments);

    assert_that(output, contains_string("file:2: Failure"));
    clear_output();

    reporter->failures++;   // Simulating another failed assert
    reporter->show_fail(reporter, "file", 3, "test_name", arguments);
    assert_that(output, contains_string("file:3: Failure:"));
    clear_output();

    // Must indicate test case completion before calling finish_test()
    send_reporter_completion_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);
    assert_that(output, is_equal_to_string(""));
}

static void wrapped_show_fail(TestReporter *reporter, const char *file, int line,
        const char *message, ...) {
   va_list arguments;
   va_start(arguments, message);
   reporter->show_fail(reporter, file, line, message, arguments);
   va_end(arguments);
}

Ensure(TextReporter, will_use_arguments_for_show_fail) {
    reporter->start_test(reporter, "test_name");

    reporter->failures++;   // Simulating a failed assert
    wrapped_show_fail(reporter, "file", 2, "test_case %s requires %i arguments", "Foo", 2);

    assert_that(output, contains_string("file:2: Failure"));
    assert_that(output, contains_string("test_case Foo requires 2 arguments"));

    clear_output();

    // Must indicate test case completion before calling finish_test()
    send_reporter_completion_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);
    assert_that(output, is_equal_to_string(""));
}

Ensure(TextReporter, will_report_non_finishing_test) {
    const int line = 666;
    reporter->start_suite(reporter, "suite_name", 1);

    send_reporter_exception_notification(reporter);
    reporter->finish_suite(reporter, "filename", line);

    assert_that(output, contains_string("1 exception"));
}

/* Issue #335: in quiet mode the final summary must still reveal skipped
   (xEnsure) and failed tests, otherwise there is no indication of them. */
Ensure(TextReporter, quiet_mode_reports_skips_in_the_summary) {
    TextReporterOptions quiet = {0};
    quiet.quiet_mode = true;
    set_reporter_options(reporter, &quiet);

    reporter->start_suite(reporter, "suite_name", 2);

    reporter->start_test(reporter, "a_pass");
    (*reporter->assert_true)(reporter, "file", 2, true, "");
    send_reporter_completion_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);

    reporter->start_test(reporter, "a_skip");
    send_reporter_skipped_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);

    reporter->finish_suite(reporter, "filename", line);

    assert_that(output, contains_string("1 pass"));
    assert_that(output, contains_string("1 skipped"));
}

/* Issue #335: a context that only suspended tests shows "S" in the dot stream. */
Ensure(TextReporter, quiet_mode_marks_a_suspended_context_with_S) {
    TextReporterOptions quiet = {0};
    quiet.quiet_mode = true;
    set_reporter_options(reporter, &quiet);

    reporter->start_suite(reporter, "run", 1);
    reporter->start_suite(reporter, "a_context", 1);
    reporter->start_test(reporter, "a_skip");
    send_reporter_skipped_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);
    reporter->finish_suite(reporter, "filename", line);   /* nested context -> "S" */

    assert_that(output, contains_string("S"));

    reporter->finish_suite(reporter, "filename", line);   /* top-level -> summary */
}

/* Issue #335: a context with both a failure and a skip shows the more severe
   "F" in the stream, but the skip is still tallied in the summary. */
Ensure(TextReporter, quiet_mode_shows_F_but_still_tallies_a_skip_in_a_mixed_context) {
    TextReporterOptions quiet = {0};
    quiet.quiet_mode = true;
    set_reporter_options(reporter, &quiet);

    reporter->start_suite(reporter, "run", 1);
    reporter->start_suite(reporter, "a_context", 2);

    reporter->start_test(reporter, "a_skip");
    send_reporter_skipped_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);

    reporter->start_test(reporter, "a_fail");
    (*reporter->assert_true)(reporter, "file", 2, false, "boom");
    send_reporter_completion_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);

    reporter->finish_suite(reporter, "filename", line);   /* context -> "F", not "S" */
    reporter->finish_suite(reporter, "filename", line);   /* top-level -> summary */

    assert_that(strstr(output, "S"), is_null);            /* the stream char is F, not S */
    assert_that(output, contains_string("skipped"));      /* but the skip is still tallied */
}

/* cgreen-runner --suite with several libraries inhibits the finish message
   for all but the last library, so they report as one suite; quiet mode
   must honour that too and not print a summary after every library. */
Ensure(TextReporter, quiet_mode_does_not_print_summary_when_finish_message_is_inhibited) {
    TextReporterOptions quiet = {0};
    quiet.quiet_mode = true;
    quiet.inhibit_finish_suite_message = true;
    set_reporter_options(reporter, &quiet);

    reporter->start_suite(reporter, "run", 1);
    reporter->start_suite(reporter, "a_context", 1);
    reporter->start_test(reporter, "a_pass");
    (*reporter->assert_true)(reporter, "file", 2, true, "");
    send_reporter_completion_notification(reporter);
    reporter->finish_test(reporter, "filename", line, NULL);
    reporter->finish_suite(reporter, "filename", line);   /* context -> "." */
    reporter->finish_suite(reporter, "filename", line);   /* top-level, inhibited */

    assert_that(output, contains_string("."));
    assert_that(output, does_not_contain_string("Completed"));
}

TestSuite *text_reporter_tests(void) {
    TestSuite *suite = create_test_suite();
    set_setup(suite, text_reporter_tests_setup);

    add_test_with_context(suite, TextReporter, will_report_beginning_and_end_of_suites);
    add_test_with_context(suite, TextReporter, will_report_passed_for_test_with_one_pass_on_completion);
    add_test_with_context(suite, TextReporter, will_report_failed_once_for_each_fail);
    add_test_with_context(suite, TextReporter, will_report_non_finishing_test);
    add_test_with_context(suite, TextReporter, quiet_mode_reports_skips_in_the_summary);
    add_test_with_context(suite, TextReporter, quiet_mode_marks_a_suspended_context_with_S);
    add_test_with_context(suite, TextReporter, quiet_mode_shows_F_but_still_tallies_a_skip_in_a_mixed_context);
    add_test_with_context(suite, TextReporter, quiet_mode_does_not_print_summary_when_finish_message_is_inhibited);

    set_teardown(suite, text_reporter_tests_teardown);
    return suite;
}
