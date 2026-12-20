/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file input.h
 * @brief Provides user command resolution.
 */

#ifndef INPUT_H
#define INPUT_H

/**
 * @brief Reads the arguments passed by the user,
 *        and calls on the appropriate procedures.
 * @param argc Arguments count, inherited from main().
 * @param argv Argument values, inherited from main().
 * @return
 */
int resolve_cmd(int argc, char **argv);

#endif /* INPUT_H */
