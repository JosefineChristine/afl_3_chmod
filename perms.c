//
// Created by jochk on 08-10-2025.
//

#include "perms.h"
#include <string.h>

// TODO: Den her funktion virker kun for en utrolig begrænset mængde input (u-r)
//
// Den skulle også gerne virke for:
// - u, g, o
// - + og -
// - r, w, x, rw, rx, wx, rwx (eller en anden rækkefølge af dem)
bool chmod(const char *input, struct perms_t *perms) {
    if (input == NULL || perms == NULL) {
        return false;
    }

    char role = input[0];
    char op = input[1];
    const char *rights = &input[2];

    if (role != 'u' && role != 'g' && role != 'o' && role != 'a') {
        return false;
    }

    if (op != '+' && op != '-') {
        return false;
    }

    uint32_t mask = 0;

    //Bygger masken
    for (int i = 0; rights[i] != '\0'; i++) {
        char r = rights[i];

        if (role == 'u' || role == 'a') {
            if (r == 'r') mask |= USER_READ;
            if (r == 'w') mask |= USER_WRITE;
            if (r == 'x') mask |= USER_EXECUTE;
        }
        if (role == 'g' || role == 'a') {
            if (r == 'r') mask |= GROUP_READ;
            if (r == 'w') mask |= GROUP_WRITE;
            if (r == 'x') mask |= GROUP_EXECUTE;
        }
        if (role == 'o' || role == 'a') {
            if (r == 'r') mask |= OTHER_READ;
            if (r == 'w') mask |= OTHER_WRITE;
            if (r == 'x') mask |= OTHER_EXECUTE;
        }
    }

    if (op == '+') {
        perms->bits |= mask;
    } else {
        perms->bits &= ~mask;
    }

    return true;
}