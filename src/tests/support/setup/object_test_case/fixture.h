//
// Created by ruz on 4/4/26.
//

#ifndef CODECRAFTERS_GIT_FIXTURE_H
#define CODECRAFTERS_GIT_FIXTURE_H
#include "object_test_case.h"

typedef struct
{
    ObjectTestCase testObject;
    ObjectTestCase testObject2;
    ObjectTestCase testObject3;
} Fixtures;

extern Fixtures fixtures;

typedef void (*FixtureSetupFn)(Fixtures* f);
typedef struct
{
    FixtureSetupFn setup;
    FixtureSetupFn clean;
} FixtureOps;


#endif //CODECRAFTERS_GIT_FIXTURE_H