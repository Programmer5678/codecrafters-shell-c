//
// Created by ruz on 4/4/26.
//

#ifndef CODECRAFTERS_GIT_FIXTURE_H
#define CODECRAFTERS_GIT_FIXTURE_H
#include "object_test_case.h"

typedef struct Fixtures Fixtures;

typedef void (*FixtureSetupFn)(Fixtures* f);
typedef struct
{
    FixtureSetupFn setup;
    FixtureSetupFn clean;
} FixtureOps;

struct Fixtures
{
    ObjectTestCase testObject;
    ObjectTestCase testObject2;
    ObjectTestCase testObject3;
};

extern Fixtures fixtures;
extern const FixtureOps testObjectOps;
extern const FixtureOps testObject2Ops;
extern const FixtureOps testObject3Ops;

#endif //CODECRAFTERS_GIT_FIXTURE_H