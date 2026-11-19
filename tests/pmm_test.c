#include "pmm.h"
#include "print.h"
#include <stddef.h>



static void test_pmm_allocation(void) {
    kprintf("\n========== ALLOCATION TESTS ==========\n");

    unsigned int page = pmm_alloc_page();

    test_result("pmm_alloc_page()", page != 0);

    if(page == 0) {
        return;
    }

    test_result("Page is aligned",
        page % PAGE_SIZE == 0);

    test_result("Page address is valid",
        page >= 0x100000);

    pmm_free_page(page);
}


// ==========================================
// TEST 2: Multiple allocations
// ==========================================

static void test_multiple_allocations(void) {
    kprintf("\n========== MULTIPLE ALLOCATIONS ==========\n");

    unsigned int a = pmm_alloc_page();
    unsigned int b = pmm_alloc_page();
    unsigned int c = pmm_alloc_page();

    test_result("Allocate A, B, C",
        a != 0 && b != 0 && c != 0);

    test_result("Allocated pages are different",
        a != 0 && b != 0 && c != 0 &&
        a != b && a != c && b != c);

    test_result("All pages are aligned",
        a != 0 && b != 0 && c != 0 &&
        a % PAGE_SIZE == 0 &&
        b % PAGE_SIZE == 0 &&
        c % PAGE_SIZE == 0);

    if(a != 0) pmm_free_page(a);
    if(b != 0) pmm_free_page(b);
    if(c != 0) pmm_free_page(c);
}


// ==========================================
// TEST 3: Memory read/write
// ==========================================

static void test_memory_access(void) {
    kprintf("\n========== MEMORY ACCESS TESTS ==========\n");

    unsigned int address = pmm_alloc_page();

    test_result("Allocate page for memory test",
        address != 0);

    if(address == 0) {
        return;
    }

    volatile unsigned int* memory =
        (volatile unsigned int*)address;

    unsigned int last_index =
        PAGE_SIZE / sizeof(unsigned int) - 1;

    // Write test patterns
    memory[0] = 0xAABBCCDD;
    memory[1] = 0x11223344;
    memory[last_index] = 0xDEADBEEF;

    // Read test patterns
    test_result("Memory read/write at beginning",
        memory[0] == 0xAABBCCDD);

    test_result("Memory read/write near beginning",
        memory[1] == 0x11223344);

    test_result("Memory read/write at end",
        memory[last_index] == 0xDEADBEEF);

    pmm_free_page(address);
}


// ==========================================
// TEST 4: Free and reallocation
// ==========================================

static void test_page_reuse(void) {
    kprintf("\n========== PAGE REUSE TESTS ==========\n");

    unsigned int a = pmm_alloc_page();

    test_result("Initial allocation", a != 0);

    if(a == 0) {
        return;
    }

    pmm_free_page(a);

    unsigned int b = pmm_alloc_page();

    test_result("Allocation after free",
        b != 0);

    test_result("Freed page is reused",
        b == a);

    if(b != 0) {
        pmm_free_page(b);
    }
}


// ==========================================
// TEST 5: Invalid free operations
// ==========================================

static void test_invalid_free(void) {
    kprintf("\n========== INVALID FREE TESTS ==========\n");

    unsigned int a = pmm_alloc_page();

    test_result("Initial allocation", a != 0);

    if(a == 0) {
        return;
    }

    // These operations must not release page A.
    pmm_free_page(0);
    pmm_free_page(a + 1);

    unsigned int b = pmm_alloc_page();

    test_result("Free NULL address",
        1);

    test_result("Unaligned free does not release page",
        b != a);

    if(b != 0) {
        pmm_free_page(b);
    }

    pmm_free_page(a);
}

static void test_repeated_allocations(void) {
    kprintf("\n========== REPEATED ALLOCATION TESTS ==========\n");

    int success = 1;

    for(unsigned int i = 0; i < 10; i++) {
        unsigned int page = pmm_alloc_page();

        if(page == 0) {
            success = 0;
            break;
        }

        if(page % PAGE_SIZE != 0) {
            success = 0;
            pmm_free_page(page);
            break;
        }

        pmm_free_page(page);
    }

    test_result("10 allocation/free cycles", success);
}

void pmm_test(void) {
    tests_passed = 0;
    tests_failed = 0;

    kprintf("\n");
    test_pmm_allocation();
    test_multiple_allocations();
    test_memory_access();
    test_page_reuse();
    test_invalid_free();
    test_repeated_allocations();

    kprintf("\n");
    kprintf("==============TEST RESULTS==============\n");

    kprintf("Passed: %d\n", tests_passed);
    kprintf("Failed: %d\n", tests_failed);
    kprintf("Total:  %d\n", tests_passed + tests_failed);

    if(tests_failed == 0) {
        kprintf("ALL PMM TESTS PASSED!\n");
    } else {
        kprintf("SOME PMM TESTS FAILED!\n");
    }
}