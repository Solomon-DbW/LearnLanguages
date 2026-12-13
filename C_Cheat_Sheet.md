# C Cheat Sheet

## Program Structure

```c
#include <stdio.h>

#define PI 3.14159

int main(void) {
    printf("Hello, C!\n");
    return 0;
}
```

Compile and run:

```sh
gcc program.c -std=c11 -Wall -Wextra -pedantic -o program
./program
```

## Types

| Type | Typical size | Example |
|---|---:|---|
| `char` | 1 byte | `'A'` |
| `_Bool` | 1 byte | `1` |
| `short` | >= 2 bytes | `-100` |
| `int` | >= 2 bytes | `42` |
| `long` | >= 4 bytes | `100000L` |
| `float` | 4 bytes | `3.14f` |
| `double` | 8 bytes | `3.1415926535` |
| `size_t` | unsigned size type | `sizeof(x)` |

Exact-width types:

```c
#include <stdint.h>
#include <stdbool.h>

int32_t i = 42;
uint64_t u = 42ULL;
bool ready = true;
```

```c
signed int x;      // positive or negative
unsigned int n;    // non-negative
const int limit = 100;
static int count;
volatile int device_status;
```

`sizeof(type or expression)` returns `size_t`; use `%zu` for `size_t`.

## Variables and Literals

```c
int a = 10;
double b = 2.5;
char c = 'c';
char s[] = "hello";
unsigned long u = 123UL;
int hex = 0xFF;
int binary = 0b1010; // non-standard extension
```

Common suffixes: `f`/`F` for `float`, `l`/`L` for `long`, `ll`/`LL` for `long long`, and `u`/`U` for unsigned.

## Operators

```c
+x -x !x ~x ++x x++ --x x--  // unary
x + y, x - y, x * y, x / y, x % y
x < y, x <= y, x > y, x >= y, x == y, x != y
x && y, x || y, !x
x & y, x | y, x ^ y, x << y, x >> y
```

Assignments:

```c
x = y;
x += y;  x -= y;  x *= y;  x /= y;  x %= y;
x &= y;  x |= y;  x ^= y;  x <<= y;  x >>= y;
```

Useful operators:

```c
&x       // address
*p       // pointee
p->field // pointer to struct member
s.field  // struct member
arr[i]   // array element (also *(arr + i))
(type)x  // cast
sizeof x // size in bytes
x ? y : z // conditional
```

Integer division truncates toward zero: `5 / 2 == 2`, `-5 / 2 == -2`.

## Control Flow

```c
if (condition) {
    // ...
} else if (other_condition) {
    // ...
} else {
    // ...
}

switch (value) {
    case 1:
        // ...
        break;
    case 2:
    case 3:
        // ...
        break;
    default:
        // ...
}

while (condition) {
    // ...
}

do {
    // runs at least once
} while (condition);

for (int i = 0; i < 10; i++) {
    if (i == 3) continue;
    if (i == 8) break;
}
```

## Functions

```c
int add(int a, int b) {
    return a + b;
}

void print_value(int value) {
    printf("%d\n", value);
}

int result = add(2, 3);
```

Pass by value; pass pointers to mutate:

```c
void increment(int *p) {
    (*p)++;
}

int x = 1;
increment(&x); // x == 2
```

## Arrays and Strings

```c
int nums[5] = {1, 2, 3, 4, 5};
int first = nums[0];
nums[4] = 10;

int matrix[2][3] = {
    {1, 2, 3},
    {4, 5, 6}
};

char text[] = "C";
char copy[32];
snprintf(copy, sizeof copy, "%s", text);
```

No bounds checking. Strings end with `'\0'`. Use `<string.h>`:

```c
strlen(s);            // length excluding terminator
strcpy(dst, src);     // unsafe; use strncpy/strlcpy if available
strncpy(dst, src, n); // may not terminate
strcmp(a, b);         // 0 if equal
strcat(dst, src);     // unsafe
snprintf(dst, n, "%s", src);
memcpy(dst, src, n);  // non-overlapping
memmove(dst, src, n); // overlapping allowed
memset(p, value, n);
```

## Pointers

```c
int x = 10;
int *p = &x;  // p points to x
*p = 20;      // x becomes 20
int **pp = &p;
```

Pointer types:

```c
int *p;       // pointer to int
int a[10];    // array
int *pa[10];  // array of pointers
int (*ap)[10]; // pointer to array
int *f(int);  // function returning pointer
int (*fp)(int); // pointer to function
```

Pointer arithmetic uses the target type's size:

```c
int a[3] = {10, 20, 30};
int *p = a;
p++;          // points to a[1]
printf("%d\n", *p);
```

Use `NULL` for no pointer. Always initialize pointers and avoid dangling pointers.

## Structures and Enums

```c
typedef struct {
    char name[50];
    int age;
} Person;

Person p = {"Ada", 36};
printf("%s\n", p.name);

Person *ptr = &p;
printf("%d\n", ptr->age);
```

```c
enum Color {
    RED,
    GREEN,
    BLUE
};

enum Color c = GREEN;
```

## Memory Management

```c
#include <stdlib.h>

int *p = malloc(10 * sizeof *p);
if (p == NULL) {
    // handle allocation failure
}

int *q = calloc(10, sizeof *q);
p = realloc(p, 20 * sizeof *p); // check result before assignment
free(p);
p = NULL;
```

- `malloc(n)` allocates uninitialized bytes.
- `calloc(n, size)` allocates zeroed memory.
- `realloc(p, n)` resizes memory.
- `free(p)` releases heap memory; do not free stack memory or twice.
- Check each allocation, and avoid memory leaks.

## Input and Output

```c
printf("int=%d double=%.2f char=%c string=%s\n", i, d, c, s);
scanf("%d", &i);

char line[100];
fgets(line, sizeof line, stdin);

FILE *fp = fopen("data.txt", "r");
if (fp != NULL) {
    fprintf(fp, "value: %d\n", i);
    fclose(fp);
}
```

Common format specifiers:

| Specifier | Value |
|---|---|
| `%d`, `%i` | `int` |
| `%u` | `unsigned int` |
| `%ld`, `%lld` | signed `long`, `long long` |
| `%zu` | `size_t` |
| `%f` | `float`/`double` |
| `%e`, `%g` | scientific/general |
| `%c` | character |
| `%s` | string |
| `%p` | pointer |
| `%%` | percent sign |

File modes include `"r"`, `"w"`, `"a"`, `"rb"`, `"wb"`, `"ab"`, and `"r+"`.

## Preprocessor

```c
#include <stdio.h>  // system header
#include "local.h"  // local header

#define NAME value
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#undef NAME

#ifdef DEBUG
    // compiled if DEBUG is defined
#endif

#if defined(DEBUG) && VERSION >= 2
    // ...
#elif ...
    // ...
#else
    // ...
#endif
```

Use header guards:

```c
#ifndef MODULE_H
#define MODULE_H

// declarations

#endif
```

## Header Organization

```c
// point.h
typedef struct { double x; double y; } Point;
Point add_points(Point a, Point b);

// point.c
#include "point.h"
Point add_points(Point a, Point b) {
    Point r = {a.x + b.x, a.y + b.y};
    return r;
}
```

Put declarations and macros in headers; put implementations in `.c` files.

## Useful Standard Headers

| Header | Purpose |
|---|---|
| `<stdio.h>` | I/O |
| `<stdlib.h>` | memory, conversion, process support |
| `<string.h>` | memory and string operations |
| `<stdint.h>` | exact-width integers |
| `<stddef.h>` | `size_t`, `NULL`, offsets |
| `<stdbool.h>` | `bool`, `true`, `false` |
| `<ctype.h>` | character classification |
| `<math.h>` | math functions (link with `-lm`) |
| `<time.h>` | time and date |
| `<errno.h>` | error numbers |

## Common Pitfalls

- Use `==`, not `=`, for comparisons.
- Do not read or write outside array bounds.
- Initialize variables and pointers.
- Incrementing a pointer depends on the pointed-to type.
- A dangling pointer refers to released or invalid storage.
- `char *p = "text";` points to readonly string data; use `char p[] = "text";` to copy.
- `scanf("%s", buf)` can overflow; prefer bounded formats or `fgets`.
- `sizeof array` in a function is `sizeof(pointer)`, unless passed with an additional length.
- Integer overflow is undefined for signed types.
- Use `<stddef.h>` or `<stdio.h>` for `size_t`/`NULL` definitions.
- Free heap memory exactly once and only after its last use.
- Returning a pointer or reference to a local variable is invalid.