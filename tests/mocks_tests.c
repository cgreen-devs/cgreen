#include <cgreen/boxed_double.h>
#include <cgreen/cgreen.h>
#include <cgreen/mocks.h>
#include <cgreen/unit.h>
#include <stdlib.h>

#ifdef __cplusplus
using namespace cgreen;
#endif

Describe(Mocks);
BeforeEach(Mocks) {}
AfterEach(Mocks) {}

static int integer_out(void) {
    return (int)mock();
}

Ensure(Mocks, default_return_value_when_no_presets_for_loose_mock) {
    cgreen_mocks_are(loose_mocks);
    assert_that(integer_out(), is_equal_to(0));
}

Ensure(Mocks, can_stub_an_integer_return) {
    expect(integer_out,
        will_return(3)
    );

    assert_that(integer_out(), is_equal_to(3));
}

Ensure(Mocks, repeats_return_value_when_set_to_always) {
    always_expect(integer_out,
        will_return(3)
    );

    assert_that(integer_out(), is_equal_to(3));
    assert_that(integer_out(), is_equal_to(3));
}

Ensure(Mocks, can_stub_an_integer_return_sequence) {
    expect(integer_out,
        will_return(1)
    );

    expect(integer_out,
        will_return(2)
    );

    expect(integer_out,
        will_return(3)
    );

    assert_that(integer_out(), is_equal_to(1));
    assert_that(integer_out(), is_equal_to(2));
    assert_that(integer_out(), is_equal_to(3));
}

Ensure(Mocks, expectations_are_reset_between_tests_with_loose_mocks) {
    cgreen_mocks_are(loose_mocks);
    assert_that(integer_out(), is_equal_to(0));
}

static char *string_out(int p1) {
    return (char *)mock(p1);
}

Ensure(Mocks, can_stub_a_string_return) {
    expect(string_out, will_return("hello"));
    assert_that(string_out(1), is_equal_to_string("hello"));
}

Ensure(Mocks, can_stub_a_string_sequence) {
    expect(string_out, will_return("hello"));
    expect(string_out, will_return("goodbye"));

    assert_that(string_out(2), is_equal_to_string("hello"));
    assert_that(string_out(3), is_equal_to_string("goodbye"));
}

static void integer_in(int i) {
    mock(i);
}

Ensure(Mocks, expecting_once_with_any_parameters) {
    expect(integer_in);
    integer_in(3);
}

Ensure(Mocks, expecting_once_with_parameter_checks_that_parameter) {
    expect(integer_in, when(i, is_equal_to(3)));
    integer_in(3);
}

Ensure(Mocks, always_expect_keeps_affirming_parameter) {
    always_expect(integer_in, when(i, is_equal_to(3)));
    integer_in(3);
    integer_in(3);
    integer_in(3);
}

Ensure(Mocks, expect_a_sequence) {
    expect(integer_in, when(i, is_equal_to(1)));
    expect(integer_in, when(i, is_equal_to(2)));
    expect(integer_in, when(i, is_equal_to(3)));
    integer_in(1);
    integer_in(2);
    integer_in(3);
}

static void string_in(const char *s) {
    mock(s);
}

Ensure(Mocks, string_expect_is_confirmed) {
    expect(string_in, when(s, is_equal_to_string("hello")));
    string_in("hello");
}

Ensure(Mocks, string_contains_expectation_is_confirmed) {
    expect(string_in, when(s, contains_string("hello")));
    string_in("alice, hello");
}

Ensure(Mocks, string_expect_is_confirmed_even_when_null) {
    expect(string_in, when(s, is_equal_to_string((char *)NULL)));
    string_in(NULL);
}

Ensure(Mocks, string_expect_sequence) {
    expect(string_in, when(s, is_equal_to_string("hello")));
    expect(string_in, when(s, is_equal_to_string("goodbye")));
    string_in("hello");
    string_in("goodbye");
}

Ensure(Mocks, expecting_once_with_non_null_parameter_checks_that_parameter) {
    expect(string_in, when(s, is_non_null));
    string_in("anything");
}

static void string_in2(const char *s2) {
    mock(s2);
}

Ensure(Mocks, expecting_twice_with_non_null_constraint_should_not_mix_them_up) {
    expect(string_in, when(s, is_not_null));
    expect(string_in2, when(s2, is_not_null));
    string_in("anything");
    string_in2("anything");
}

Ensure(Mocks, expecting_twice_with_is_null_constraint_should_not_mix_them_up) {
    expect(string_in, when(s, is_null));
    expect(string_in2, when(s2, is_null));
    string_in(NULL);
    string_in2(NULL);
}


static void bool_in(bool b) {
    mock(b);
}
static void bool_in2(bool b2) {
    mock(b2);
}

Ensure(Mocks, expecting_twice_with_is_true_constraint_should_not_mix_them_up) {
    expect(bool_in, when(b, is_true));
    expect(bool_in2, when(b2, is_true));
    bool_in(true);
    bool_in2(true);
}

Ensure(Mocks, expecting_twice_with_is_false_constraint_should_not_mix_them_up) {
    expect(bool_in, when(b, is_false));
    expect(bool_in2, when(b2, is_false));
    bool_in(false);
    bool_in2(false);
}

static void double_in(double d) {
    mock(box_double(d));
}

Ensure(Mocks, double_expect_is_confirmed) {
    expect(double_in, when(d, is_equal_to_double(3.14)));
    double_in(3.14);
}

Ensure(Mocks, double_expect_sequence) {
    expect(double_in, when(d, is_equal_to_double(1.0)));
    expect(double_in, when(d, is_equal_to_double(2.0)));
    double_in(1.0);
    double_in(2.0);
}


/* non-static to avoid "unused" warning in C++ as long as
   'can_always_return_double' does not work in C++ */
double double_out(void) {
    /* TODO: For v2 this should change to "return mock_double();" */
    return unbox_double(mock());
}

#ifndef __cplusplus
/* TODO: This does not work in C++ because of the overloading of
   assert_that() which currently has no match for double */
Ensure(Mocks, can_return_double) {
    expect(double_out, will_return_double(4.23));
    assert_that_double(double_out(), is_equal_to_double(4.23));
}

Ensure(Mocks, can_always_return_double) {
    always_expect(double_out, will_return_double(4.23));
    assert_that_double(double_out(), is_equal_to_double(4.23));
    assert_that_double(double_out(), is_equal_to_double(4.23));
    assert_that_double(double_out(), is_equal_to_double(4.23));
}
#endif


typedef struct {
    int field;
} S;

/* The mock function */
S func(void) {
    S s;
    S *sp;

    sp = (S *)mock();

    /* Copy content of struct pointed to by returned value */
    memcpy(&s, sp, sizeof(S));

    /* Return it */
    return s;
}

Ensure(Mocks, can_return_struct) {
    /* Allocate a struct */
    S *sp = (S *)malloc(sizeof(S));

    /* Prime one field */
    sp->field = 42;

    /* Expect a call and return a pointer to the struct */
    expect(func, will_return(sp));

    /* Call our mock function which returns a struct */
    S ret = func();

    /* And assert that the field in the returned struct is propagated */
    assert_that(ret.field, is_equal_to(42));

    free(sp);
}

static void mixed_parameters(int i, const char *s) {
    mock(i, s);
}

Ensure(Mocks, confirming_multiple_parameters_multiple_times) {
    expect(mixed_parameters,
        when(i, is_equal_to(1)),
        when(s, is_equal_to_string("Hello"))
    );
    expect(mixed_parameters,
        when(i, is_equal_to(2)),
        when(s, is_equal_to_string("Goodbye"))
    );

    mixed_parameters(1, "Hello");
    mixed_parameters(2, "Goodbye");
}

static int sample_mock(int i, const char *s) {
    return (int)mock(i, s);
}

Ensure(Mocks, can_mock_full_function_call) {
    expect(sample_mock,
        will_return(5),
        when(i, is_equal_to(666)),
        when(s, is_equal_to_string("devil"))
    );

    assert_that(sample_mock(666, "devil"), is_equal_to(5));
}

/* A trailing comma used to make the terminating null a 32-bit int,
   which on x86-64 left garbage in the upper half when there were
   enough constraints for it to be passed on the stack (issue #201) */
Ensure(Mocks, can_have_trailing_comma_in_expect) {
    expect(sample_mock,
        will_return(5),
        when(i, is_equal_to(666)),
        when(s, is_equal_to_string("devil")),
    );

    assert_that(sample_mock(666, "devil"), is_equal_to(5));
}

Ensure(Mocks, can_have_trailing_comma_in_always_expect) {
    always_expect(sample_mock,
        will_return(5),
        when(i, is_equal_to(666)),
        when(s, is_equal_to_string("devil")),
    );

    assert_that(sample_mock(666, "devil"), is_equal_to(5));
    assert_that(sample_mock(666, "devil"), is_equal_to(5));
}

Ensure(Mocks, can_have_trailing_comma_in_never_expect) {
    never_expect(sample_mock,
        when(i, is_equal_to(666)),
        when(s, is_equal_to_string("devil")),
    );
}

Ensure(Mocks, when_called_with_always_should_not_tally_counts) {
    always_expect(string_out,
        will_return(5),
        when(i, is_equal_to(666)),
        when(s, is_equal_to_string("devil"))
    );
}

Ensure(Mocks, can_mock_full_sequence) {
    expect(sample_mock,
       will_return(5),
       when(i, is_equal_to(666)),
       when(s, is_equal_to_string("devil"))
    );

    expect(sample_mock,
        will_return(6),
        when(i, is_equal_to(667)),
        when(s, is_equal_to_string("beastie"))
    );

    assert_that(sample_mock(666, "devil"), is_equal_to(5));
    assert_that(sample_mock(667, "beastie"), is_equal_to(6));
}

Ensure(Mocks, can_always_mock_full_function_call) {
    always_expect(sample_mock,
        will_return(5),
        when(i, is_equal_to(666)),
        when(s, is_equal_to_string("devil"))
    );

    assert_that(sample_mock(666, "devil"), is_equal_to(5));
    assert_that(sample_mock(666, "devil"), is_equal_to(5));
    assert_that(sample_mock(666, "devil"), is_equal_to(5));
}

static void sample_mock_with_parameters_without_space_between_them(int i, const char *s) {
    mock(i,s);
}

Ensure(Mocks, can_mock_full_function_call_when_there_is_no_space_between_parameters) {
    expect(sample_mock_with_parameters_without_space_between_them,
        when(i, is_equal_to(666)),
        when(s, is_equal_to_string("devil"))
    );

    sample_mock_with_parameters_without_space_between_them(666, "devil");
}

typedef struct {
    double a;
    double b;
    const char *name;
} LargerThanIntptr;

static void out_param_mock(LargerThanIntptr* result) {
    mock(result);
}


Ensure(Mocks, can_stub_an_out_parameter) {
    LargerThanIntptr actual = { 3.14, 6.66, "bob" };
    LargerThanIntptr local = { 4.13, 7.89, "alice" };

    expect(out_param_mock,
        will_set_contents_of_output_parameter(result, &actual, sizeof(LargerThanIntptr))
    );

    out_param_mock(&local);
    assert_that_double(actual.a, is_equal_to_double(local.a));
    assert_that_double(actual.b, is_equal_to_double(local.b));
    assert_that(actual.name, is_equal_to_string(local.name));
    assert_that(&local, is_equal_to_contents_of(&actual, sizeof(LargerThanIntptr)));
}

static void mocked_read(char *ch) {
    mock(ch);
}

Ensure(Mocks, can_stub_a_char_out_parameter) {
    char stubbed_char = 'a';
    char returned_char;
    expect(mocked_read,
           will_set_contents_of_output_parameter(ch, &stubbed_char, 1));
    mocked_read(&returned_char);
    assert_that(returned_char, is_equal_to(stubbed_char));
}

static void int_out_mock(int *out) {
    mock(out);
}

/* Issue #337: the source value must be copied at expect() time, not
   referenced at mock-call time. Here the source is a local in a helper
   that has already returned -- and whose stack slot is reused by the
   second call -- before the mock runs. */
static void queue_int_output(int value) {
    int local = value;
    expect(int_out_mock, will_set_contents_of_output_parameter(out, &local, sizeof(local)));
}

Ensure(Mocks, set_contents_copies_source_value_at_expect_time) {
    queue_int_output(111);
    queue_int_output(222);

    int first = 0, second = 0;
    int_out_mock(&first);
    int_out_mock(&second);

    assert_that(first, is_equal_to(111));
    assert_that(second, is_equal_to(222));
}

Ensure(Mocks, can_set_a_scalar_int_output_parameter_from_a_literal) {
    int result = 0;
    expect(int_out_mock, will_set_scalar_output_parameter(out, 42));
    int_out_mock(&result);
    assert_that(result, is_equal_to(42));
}

static void short_out_mock(short *out) {
    mock(out);
}

Ensure(Mocks, can_set_a_scalar_short_output_parameter) {
    short result = 0;
    expect(short_out_mock, will_set_scalar_output_parameter(out, (short)0x1234));
    short_out_mock(&result);
    assert_that(result, is_equal_to(0x1234));
}

static void long_long_out_mock(long long *out) {
    mock(out);
}

/* The width follows the value's own type via sizeof(value): a >32-bit value
   through a long long out-parameter must survive whole (not truncated to int). */
Ensure(Mocks, scalar_output_parameter_width_follows_the_value_type) {
    long long result = 0;
    expect(long_long_out_mock, will_set_scalar_output_parameter(out, 0x1122334455LL));
    long_long_out_mock(&result);
    assert_that(result, is_equal_to(0x1122334455LL));
}

/* Issue #202: a mock called with a NULL out-parameter must not write into it. */
Ensure(Mocks, set_contents_does_not_write_to_a_null_out_parameter) {
    int value = 42;
    expect(int_out_mock, will_set_contents_of_output_parameter(out, &value, sizeof(value)));
    int_out_mock(NULL);   /* used to segfault by writing into NULL */
    assert_that(true);    /* reaching here means it did not crash */
}

// function which when mocked will be referred to by preprocessor macro
static void function_macro_mock(void) {
    mock();
}

#define FUNCTION_MACRO function_macro_mock

Ensure(Mocks, can_mock_a_function_macro) {

    // expect to mock by real function name
    expect(function_macro_mock);

    function_macro_mock();

    // expect to mock by macro function name
    expect(FUNCTION_MACRO);

    FUNCTION_MACRO();
}

#undef FUNCTION_MACRO

static void simple_mocked_function(int first, int second) {
    mock(first, second);
}

Ensure(Mocks, constraint_number_of_calls_when_no_when_is_present) {
    expect(simple_mocked_function, times(2));
    simple_mocked_function(1, 2);
    simple_mocked_function(1, 2);
}

Ensure(Mocks, constraint_number_of_calls_when_is_present) {
    expect(simple_mocked_function, when(first, is_equal_to(1)), times(2));
    simple_mocked_function(1, 2);
    simple_mocked_function(1, 2);
}

Ensure(Mocks, constraint_number_of_calls_when_multiple_expectations_are_present) {
    expect(simple_mocked_function, when(first, is_equal_to(1)), times(2));
    expect(simple_mocked_function, when(first, is_equal_to(2)), times(1));
    simple_mocked_function(1, 2);
    simple_mocked_function(1, 2);
    simple_mocked_function(2, 2);
}

Ensure(Mocks, constraint_number_of_calls_order_of_expectations_matter) {
    expect(simple_mocked_function, when(first, is_equal_to(1)), times(1));
    expect(simple_mocked_function, when(first, is_equal_to(2)), times(1));
    expect(simple_mocked_function, when(first, is_equal_to(1)), times(1));
    simple_mocked_function(1, 2);
    simple_mocked_function(2, 2);
    simple_mocked_function(1, 2);
}

Ensure(Mocks, can_capture_parameter) {
    int captured_first = 0;
    int captured_second = 0;

    expect(simple_mocked_function,
           will_capture_parameter(first, captured_first),
           will_capture_parameter(second, captured_second));
    simple_mocked_function(0x12345678, 0x76543210);
    assert_that(captured_first, is_equal_to_hex(0x12345678));
    assert_that(captured_second, is_equal_to_hex(0x76543210));
}

static int changed_by_sideeffect = 1;
static int mock_with_side_effect(void) {
    return (int)mock();
}
static void the_sideeffect(void * data) {
    assert_that(*(int*)data, is_equal_to(99));
    changed_by_sideeffect = 2;
}

Ensure(Mocks, mock_expect_with_side_effect) {
    int data_passed_to_sideeffect = 99;
    expect(mock_with_side_effect,
           with_side_effect(&the_sideeffect, &data_passed_to_sideeffect),
           will_return(22));

    assert_that(mock_with_side_effect(), is_equal_to(22));

    assert_that(changed_by_sideeffect, is_equal_to(2));
}


typedef struct Struct {
    int height;
    int weight;
} Struct;

Struct retrieveStruct(void) {
    Struct *struct_p = (Struct *)mock();
    Struct the_struct = *struct_p;
    free(struct_p);
    return the_struct;
}

Ensure(Mocks, can_return_by_value) {
    Struct someStruct = {.height = 10, .weight = 20};
    expect(retrieveStruct, will_return_by_value(someStruct, sizeof(Struct)));
    someStruct.height = 30;

    Struct actualStruct = retrieveStruct();
    assert_that(actualStruct.weight, is_equal_to(20));
    assert_that(actualStruct.height, is_equal_to(10));
}

Ensure(Mocks, can_return_by_value_without_a_size) {
    Struct someStruct = {.height = 10, .weight = 20};
    expect(retrieveStruct, will_return_by_value(someStruct));   /* size taken from sizeof(someStruct) */
    someStruct.height = 30;

    Struct actualStruct = retrieveStruct();
    assert_that(actualStruct.weight, is_equal_to(20));
    assert_that(actualStruct.height, is_equal_to(10));
}

Struct retrieveSpecialStruct(int structNumber) {
    Struct *struct_p = (Struct *)mock(structNumber);
    Struct the_struct = *struct_p;
    free(struct_p);
    return the_struct;
}

Ensure(Mocks, can_return_by_value_depending_on_input_parameter) {
    Struct struct1 = {.height = 10, .weight = 20};
    Struct struct2 = {.height = 5, .weight = 33};
    expect(retrieveSpecialStruct, will_return_by_value(struct1, sizeof(Struct)),
           when(structNumber, is_equal_to(1)));
    expect(retrieveSpecialStruct, will_return_by_value(struct2, sizeof(Struct)),
           when(structNumber, is_equal_to(2)));
    struct1.height = 30;

    Struct retrievedStruct1 = retrieveSpecialStruct(1);
    assert_that(retrievedStruct1.weight, is_equal_to(20));
    assert_that(retrievedStruct1.height, is_equal_to(10));
    Struct retrievedStruct2 = retrieveSpecialStruct(2);
    assert_that(retrievedStruct2.weight, is_equal_to(33));
    assert_that(retrievedStruct2.height, is_equal_to(5));
}

TestSuite *mock_tests(void) {
    TestSuite *suite = create_test_suite();
    add_test_with_context(suite, Mocks, default_return_value_when_no_presets_for_loose_mock);
    add_test_with_context(suite, Mocks, can_stub_an_integer_return);
    add_test_with_context(suite, Mocks, repeats_return_value_when_set_to_always);
    add_test_with_context(suite, Mocks, can_stub_an_integer_return_sequence);
    add_test_with_context(suite, Mocks, expectations_are_reset_between_tests_with_loose_mocks);
    add_test_with_context(suite, Mocks, can_stub_a_string_return);
    add_test_with_context(suite, Mocks, can_stub_a_string_sequence);
    add_test_with_context(suite, Mocks, expecting_once_with_any_parameters);
    add_test_with_context(suite, Mocks, expecting_once_with_parameter_checks_that_parameter);
    add_test_with_context(suite, Mocks, always_expect_keeps_affirming_parameter);
    add_test_with_context(suite, Mocks, expect_a_sequence);
    add_test_with_context(suite, Mocks, string_expect_is_confirmed);
    add_test_with_context(suite, Mocks, string_expect_is_confirmed_even_when_null);
    add_test_with_context(suite, Mocks, string_expect_sequence);
    add_test_with_context(suite, Mocks, expecting_once_with_non_null_parameter_checks_that_parameter);
    add_test_with_context(suite, Mocks, double_expect_is_confirmed);
    add_test_with_context(suite, Mocks, double_expect_sequence);
    add_test_with_context(suite, Mocks, confirming_multiple_parameters_multiple_times);
    add_test_with_context(suite, Mocks, can_mock_full_function_call);
    add_test_with_context(suite, Mocks, can_have_trailing_comma_in_expect);
    add_test_with_context(suite, Mocks, can_have_trailing_comma_in_always_expect);
    add_test_with_context(suite, Mocks, can_have_trailing_comma_in_never_expect);
    add_test_with_context(suite, Mocks, when_called_with_always_should_not_tally_counts);
    add_test_with_context(suite, Mocks, can_mock_full_sequence);
    add_test_with_context(suite, Mocks, can_always_mock_full_function_call);
    add_test_with_context(suite, Mocks, can_mock_full_function_call_when_there_is_no_space_between_parameters);
    add_test_with_context(suite, Mocks, can_stub_an_out_parameter);
    add_test_with_context(suite, Mocks, set_contents_copies_source_value_at_expect_time);
    add_test_with_context(suite, Mocks, can_set_a_scalar_int_output_parameter_from_a_literal);
    add_test_with_context(suite, Mocks, can_set_a_scalar_short_output_parameter);
    add_test_with_context(suite, Mocks, scalar_output_parameter_width_follows_the_value_type);
    add_test_with_context(suite, Mocks, set_contents_does_not_write_to_a_null_out_parameter);
    add_test_with_context(suite, Mocks, string_contains_expectation_is_confirmed);
    add_test_with_context(suite, Mocks, can_mock_a_function_macro);
    add_test_with_context(suite, Mocks, constraint_number_of_calls_when_no_when_is_present);
    add_test_with_context(suite, Mocks, constraint_number_of_calls_when_is_present);
    add_test_with_context(suite, Mocks, constraint_number_of_calls_when_multiple_expectations_are_present);
    add_test_with_context(suite, Mocks, constraint_number_of_calls_order_of_expectations_matter);
    add_test_with_context(suite, Mocks, mock_expect_with_side_effect);
    add_test_with_context(suite, Mocks, can_return_by_value);
    add_test_with_context(suite, Mocks, can_return_by_value_without_a_size);
    add_test_with_context(suite, Mocks, can_return_by_value_depending_on_input_parameter);

    return suite;
}
