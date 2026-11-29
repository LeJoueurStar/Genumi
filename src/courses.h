#ifndef COURSES_H
#define COURSES_H
#include <stdbool.h>
#include <stdint.h>
void course_reset(void);
void course_set_ex_seq(uint32_t v);
void course_ex_persist_hook(uint32_t seq);
bool course_answer(const char *q, char *out, int cap);
bool exercise_answer(const char *q, char *out, int cap);
#endif
