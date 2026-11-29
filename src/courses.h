#ifndef COURSES_H
#define COURSES_H
#include <stdbool.h>
void course_reset(void);
bool course_answer(const char *q, char *out, int cap);
bool exercise_answer(const char *q, char *out, int cap);
#endif
