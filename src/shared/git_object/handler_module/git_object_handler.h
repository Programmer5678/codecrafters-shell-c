//
// Created by ruz on 3/29/26.
//

#ifndef CODECRAFTERS_GIT_GIT_OBJECT_HANDLER_H
#define CODECRAFTERS_GIT_GIT_OBJECT_HANDLER_H

#include "../type_module/git_object_type.h"

typedef struct
{
    GitObjectType type;
} GitObjectHandler;

bool equalsGitObjectHandler( GitObjectHandler o1, GitObjectHandler o2 );

#endif //CODECRAFTERS_GIT_GIT_OBJECT_HANDLER_H
