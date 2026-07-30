//============================================================================
// Name        : DesignByContract.h
// Author      : Serge Demeyer, modified by Kasper Engelen
// Version     :
// Copyright   : Project Software Engineering - BA1 Informatica - Serge Demeyer - University of Antwerp
// Description : Declarations for design by contract in C++
//============================================================================
#pragma once

// #include <assert.h>

// #define REQUIRE(assertion, what)
// 	if (!(assertion)) __assert (what, __FILE__, __LINE__)

// #define ENSURE(assertion, what)
// 	if (!(assertion)) __assert (what, __FILE__, __LINE__)


#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Interne helperfunctie die een contractschending rapporteert en het programma afbreekt.
 * @param expr De tekstvorm van de gefaalde expressie.
 * @param file Het bronbestand waarin de schending optrad.
 * @param line Het regelnummer van de schending.
 * @param msg Optionele beschrijving van de contractvereiste.
 */
[[maybe_unused]] static void contract_fail(
    const char *expr,
    const char *file,
    int line,
    const char *msg)
{
    fprintf(stderr,
            "Contract violation\n"
            "  Expression: %s\n"
            "  Message:    %s\n"
            "  Location:   %s:%d\n",
            expr,
            msg ? msg : "(none)",
            file,
            line);

    abort();
}

/**
 * @def REQUIRE(assertion, what)
 * @brief Precondition-check: breekt het programma af als @p assertion niet geldt.
 * @param assertion De te controleren expressie (moet true zijn).
 * @param what      Beschrijving van de vereiste die geschonden is.
 */
#define REQUIRE(assertion, what) \
    do { \
        if (!(assertion)) \
            contract_fail(#assertion, __FILE__, __LINE__, what); \
    } while (0)

/**
 * @def ENSURE(assertion, what)
 * @brief Postcondition-check: breekt het programma af als @p assertion niet geldt.
 * @param assertion De te controleren expressie (moet true zijn).
 * @param what      Beschrijving van de garantie die geschonden is.
 */
#define ENSURE(assertion, what) \
    do { \
        if (!(assertion)) \
            contract_fail(#assertion, __FILE__, __LINE__, what); \
    } while (0)
