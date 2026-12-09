#ifndef UNIT_HANDLEBODY_H
#define UNIT_HANDLEBODY_H

/** Amiga dos handles, para observar o corpo e a contagem de referencias. */
class UnitHandleBodyTests {
public:
    static void unit_Handle_systemMain();
    static void unit_Handle_lifeCycle();
    static void unit_Handle_domainClasses();
    static void unit_Handle_deepCopy();
};

void run_unit_test_HandleBody();

#endif
