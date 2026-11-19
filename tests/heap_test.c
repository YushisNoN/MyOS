#include "heap.h"
#include "print.h"
#include <stddef.h>


static int tests_passed = 0;
static int tests_failed = 0;

static void test_result(const char* name, int condition) {
    if (condition) {
        tests_passed++;
        kprintf("[PASS] %s\n", name);
    } else {
        tests_failed++;
        kprintf("[FAIL] %s\n", name);
    }
}

void heap_test(void) {
    tests_passed = 0;
    tests_failed = 0;

    kprintf("\n========== HEAP TESTS ==========\n");

    // Тест 1: выделение памяти
    void* a = kmalloc(16);
    test_result("kmalloc(16)", a != NULL);

    // Тест 2: запись и чтение
    if (a != NULL) {
        unsigned char* ptr = (unsigned char*)a;

        ptr[0] = 0xAA;
        ptr[1] = 0xBB;
        ptr[2] = 0xCC;

        test_result("Memory read/write",
            ptr[0] == 0xAA &&
            ptr[1] == 0xBB &&
            ptr[2] == 0xCC
        );
    }

    // Тест 3: несколько выделений
    void* b = kmalloc(32);
    void* c = kmalloc(64);

    test_result("Multiple allocations",
        b != NULL && c != NULL
    );

    // Тест 4: указатели не совпадают
    test_result("Pointers are different",
        a != b && a != c && b != c
    );

    // Тест 5: освобождение
    kfree(a);
    kfree(b);
    kfree(c);

    test_result("Free completed", 1);

    // Тест 6: повторное выделение
    void* d = kmalloc(16);
    test_result("Allocation after free", d != NULL);

    kfree(d);

    // Тест 7: нулевой размер
    void* e = kmalloc(0);
    test_result("kmalloc(0) returns NULL", e == NULL);

    // Тест 8: освобождение NULL
    kfree(NULL);
    test_result("kfree(NULL)", 1);

    kprintf("\n========== RESULTS ==========\n");
    kprintf("Passed: %d\n", tests_passed);
    kprintf("Failed: %d\n", tests_failed);
}