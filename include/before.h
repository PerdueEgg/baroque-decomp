/* The compiler does not start afresh with every function: once it has seen a long stretch of code without a branch
 * (some sixteen statements), it arranges the instructions of everything after it a little differently. In the original each
 * floor was one big source file, so every function had such code before it. Our sources are small; this function stands for
 * what came before. It does nothing, nobody calls it, and the build leaves it out. (docs/compiler-notes.md) */
#ifndef BEFORE_H
#define BEFORE_H
#define TWICE(x) x x
void code_before(s32 *p) {
    TWICE(TWICE(TWICE(TWICE(TWICE(p[0] += p[1];)))))
}
#undef TWICE
#endif
