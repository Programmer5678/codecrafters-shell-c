//
// Created by ruz on 4/4/26.
//

#include "git_object_handler.h"

bool equalsGitObjectHandler( GitObjectHandler o1, GitObjectHandler o2 )
{
    return o1.type == o2.type;
}