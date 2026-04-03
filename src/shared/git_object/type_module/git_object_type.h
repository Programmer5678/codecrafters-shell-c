//
// Created by ruz on 4/1/26.
//

#ifndef CODECRAFTERS_GIT_GIT_OBJECT_TYPE_H
#define CODECRAFTERS_GIT_GIT_OBJECT_TYPE_H

typedef enum
{
    BLOB
    ,TREE
} GitObjectType;

static char* typeAsStr(GitObjectType type)
{
    if (type == BLOB)
    {
        return "blob";
    }
    else if (type == TREE)
    {
        return "tree";
    }
    else
    {
        return "SHIT";
    }
}


#endif //CODECRAFTERS_GIT_GIT_OBJECT_TYPE_H