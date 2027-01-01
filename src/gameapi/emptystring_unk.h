#pragma once
// Every object of batman/ and gameapi/ starts its .data with the "bad allocation"
// pointer that <new> defines; nu2api and the first object, pccontrol_unk.cpp, have none.

#include <new>
