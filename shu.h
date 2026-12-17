/*  shu.h

    Single Header Utils (or "shu" for short)
    ...is an stb-style single-header library, containing a tiny package of common utils i'm constantly using in my C projects

    This is a purely personal project, hence it was not designed to be used in production
    But in case you find some of the code useful, feel free to copy without asking for permission

    This library contains:
    - Logging utils
    - String slice utils
    - Dynamic arrays

    To use this library, do:
      #define SHU_IMPLEMENTATION
    in exactly one C or C++ file before including shu.h

    sorry for the lack of documentation, this is not really that serious of a project and it's not meant for wide use
    you can read the following ~200 lines of source code if you're really interested, it basically serves as documentation



    MIT License

    Copyright (c) 2026 Saveliy Yakovlev

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE.
*/

#pragma once
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include <unistd.h>
#include <stdbool.h>

#define ANSI_START "\x1B["
#define ANSI_BLACK "30"
#define ANSI_RED "31"
#define ANSI_GREEN "32"
#define ANSI_YELLOW "33"
#define ANSI_BLUE "34"
#define ANSI_MAGENTA "35"
#define ANSI_CYAN "36"
#define ANSI_WHITE "37"
#define ANSI_END "m"

#define ANSI_RESET "\x1B[m"

#define ANSI_INFO "\x1B[01;36m"
#define ANSI_VINFO "\x1B[90m"
#define ANSI_ERROR "\x1B[01;31m"

bool __use_ansi_err = true;
bool __use_ansi_out = true;

// checks for ansi usage and enables it on windows (NO_COLOR compliant)
void check_ansi(void) {
#if defined(_WIN32) || defined(WIN32) || defined(__CYGWIN__) || defined(__MINGW32__) || defined(__BORLANDC__)
    char *val = NULL;
    size_t len = 0;
    _dupenv_s(&val, &len, "NO_COLOR");
    bool keepcol = (val == NULL || val[0] == '\0');
    __use_ansi_err = _isatty(_fileno(stderr)) && keepcol;
    __use_ansi_out = _isatty(_fileno(stdout)) && keepcol;
    free(val);
    if (__use_ansi_err || __use_ansi_out) system("chcp 65001>nul");
#else
    char *val = getenv("NO_COLOR");
    bool keepcol = (val == NULL || val[0] == '\0');
    __use_ansi_err = isatty(STDERR_FILENO) && keepcol;
    __use_ansi_out = isatty(STDOUT_FILENO) && keepcol;
#endif
}

// string slice by pointers to original string
typedef struct {
    char *l;
    char *r;
    char *_alloc; // for sl_free, since l is not always the start of the string
} strsl;

// get strsl reference to string
strsl sl_ref(char *str);
// copy string and make an slstr
strsl sl_toslice(const char *str);
// null terminate the slice (warning! not undoable)
char *sl_tostring(strsl sl);
// resize strsl, fixing l in place
void sl_resize(strsl *sl, size_t size);
// concatenate slstr and create new one
strsl sl_cat(strsl sl1, strsl sl2);
// trim chars from left of strsl
void sl_triml(strsl *sl);
// trim chars from right of strsl
void sl_trimr(strsl *sl);
// trim chars from both sides of strsl
void sl_trim(strsl *sl);
// delete chars in group from left of strsl
void sl_dell(strsl *sl, const char *group);
// delete chars in group from right of strsl
void sl_delr(strsl *sl, const char *group);
// check if two strsl are pointing to the same memory
bool sl_eq(strsl sl1, strsl sl2);
// free original string reference of the strsl
void sl_free(strsl sl);

// macro stringify
#define mstr(s) #s
// double layer macro stringify
#define mstr2(s) mstr(s)

// prints an error printf-style
#define print_err(format, ...) do {if (__use_ansi_err) {fprintf(stderr, ANSI_ERROR __FILE__ ":" mstr2(__LINE__) ": error: " ANSI_RESET format "\n", ##__VA_ARGS__); exit(1);} else {fprintf(stderr, __FILE__ ":" mstr2(__LINE__) ": error: " format "\n", ##__VA_ARGS__); exit(1);}} while(0)
// prints an error with perror (uses errno)
#define print_eerr(msg) do {if (__use_ansi_err) {perror(ANSI_ERROR __FILE__ ":" mstr2(__LINE__) ": error: " ANSI_RESET msg); exit(1);} else {perror(__FILE__ ":" mstr2(__LINE__) ": error: " msg; exit(1);}} while(0)
// prints an error printf-style and aborts
#define print_fatal_err(format, ...) do {if (__use_ansi_err) {fprintf(stderr, ANSI_ERROR __FILE__ ":" mstr2(__LINE__) ": fatal error: " ANSI_RESET format "\n", ##__VA_ARGS__); abort();} else {fprintf(stderr, __FILE__ ":" mstr2(__LINE__) ": error: " format "\n", ##__VA_ARGS__); abort();}} while(0)
// prints an error with perror (uses errno) and aborts
#define print_fatal_eerr(msg) do {if (__use_ansi_err) {perror(ANSI_ERROR __FILE__ ":" mstr2(__LINE__) ": fatal error: " ANSI_RESET msg); abort();} else {perror(__FILE__ ":" mstr2(__LINE__) ": error: " msg); abort();}} while(0)

#ifdef LOG_VERBOSEINFO
// prints info printf-style
#define print_info(format, ...) if (__use_ansi_out) printf(ANSI_INFO __FILE__ ":" mstr2(__LINE__) ": info: " ANSI_RESET format "\n", ##__VA_ARGS__); else printf(__FILE__ ":" mstr2(__LINE__) ": info: " format "\n", ##__VA_ARGS__)
// prints verbose info printf-style
#define print_vinfo(format, ...) if (__use_ansi_out) printf(ANSI_VINFO __FILE__ ":" mstr2(__LINE__) ": vinfo: " format ANSI_RESET "\n", ##__VA_ARGS__); else printf(__FILE__ ":" mstr2(__LINE__) ": vinfo: " format "\n", ##__VA_ARGS__)
#else
#ifdef LOG_INFO
// prints info printf-style
#define print_info(format, ...) if (__use_ansi_out) printf(ANSI_INFO __FILE__ ":" mstr2(__LINE__) ": info: " ANSI_RESET format "\n", ##__VA_ARGS__); else printf(__FILE__ ":" mstr2(__LINE__) ": info: " format "\n", ##__VA_ARGS__)
// prints verbose info printf-style (if LOG_VERBOSEINFO is defined)
#define print_vinfo(format, ...) {}
#else
// prints info printf-style (if LOG_INFO or LOG_VERBOSEINFO is defined)
#define print_info(format, ...) {}
// prints verbose info printf-style (if LOG_VERBOSEINFO is defined)
#define print_vinfo(format, ...) {}
#endif
#endif

// like print_err but with condition
#define assert(b, format, ...) do {if(!(b)) print_err(format, ##__VA_ARGS__)} while(0)
// like print_fatal_err but with condition
#define assert_fatal(b, format, ...) do {if(!(b)) print_fatal_err(format, ##__VA_ARGS__)} while(0)
// like print_eerr but with condition
#define eassert(b, msg) do {if(!(b)) print_eerr(msg)} while(0)
// like print_fatal_eerr but with condition
#define eassert_fatal(b, msg) do {if(!(b)) print_fatal_eerr(msg);} while(0)

// dynamic array struct template
#define da_template(type) type *items; size_t capacity; size_t count
// append to dynamic array
#define da_append(da, item) do {\
    if (da.capacity <= da.count) {\
        da.capacity = da.capacity == 0 ? 256 : da.capacity*2;\
        da.items = realloc(da.items, da.capacity*sizeof(*da.items));\
    }\
    da.items[da.count++] = item;\
} while(0)
// resize dynamic array
#define da_resize(da, cap) do {\
    da.capacity = cap\
    da.items = realloc(da.items, da.capacity*sizeof(*da.items));\
} while(0)
// free dynamic array by calling func on each element
#define da_free(da, func) do {\
    for (size_t i = 0; i < da.count; i++) func(da.items[i]);\
    free(da.items);\
} while(0)
// print dynamic array by format on each element
#define da_print(da, format) do {\
    for (size_t i = 0; i < da.count; i++) printf(format, da.items[i]);\
    printf("\n");\
} while(0)
// print dynamic array by function on each element
#define da_func_print(da, func, format) do {\
    for (size_t i = 0; i < da.count; i++) printf(format, func(da.items[i]));\
    printf("\n");\
} while(0)
// iterate over array using variable with type and name (... what was i even thinking...)
// #define da_iter(da, type, name) for (type name = 0; name < da.count; name++)

#ifdef SHU_IMPLEMENTATION
char *sl_tostring(strsl sl) {
    *sl.r = '\0';
    return sl.l;
}
strsl sl_ref(char *str) {
    return (strsl){str, str+strlen(str), str};
}
strsl sl_toslice(const char *str) {
    char *copy = strdup(str);
    return (strsl){copy, copy+strlen(str), copy};
}
void sl_resize(strsl *sl, size_t size) {
    sl->r = sl->l+size;
}
strsl sl_cat(strsl sl1, strsl sl2) {
    size_t len1 = sl1.r-sl1.l;
    size_t len2 = sl2.r-sl2.l;
    char *str = malloc(len1+len2+1);
    memcpy(str, sl1.l, len1);
    memcpy(str+len1, sl2.l, len2);
    return (strsl){str, str+len1+len2, str};
}
void sl_triml(strsl *sl) {
    for (; isspace(*sl->l) && sl->l < sl->r; sl->l++);
}
void sl_trimr(strsl *sl) {
    for (; isspace(*(sl->r-1)) && sl->r > sl->l; sl->r--);
}
void sl_trim(strsl *sl) {
    sl_triml(sl);
    sl_trimr(sl);
}
void sl_dell(strsl *sl, const char *group) {
    for (; strchr(group, *sl->l) != NULL && sl->l < sl->r; sl->l++);
}
void sl_delr(strsl *sl, const char *group) {
    for (; strchr(group, *(sl->r-1)) != NULL && sl->r > sl->l; sl->r--);
}
bool sl_eq(strsl sl1, strsl sl2) {
    return sl1.l == sl2.l && sl1.r == sl2.r;
}
void sl_free(strsl sl) {
    free(sl._alloc);
}
#endif