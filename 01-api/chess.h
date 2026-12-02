#ifndef CHESS_H
#define CHESS_H
/* Rectangular, nonempty array of NUL-terminated strings, followed by NULL.
 * Inputs are borrowed and never modified. Results are independent images.
 * Invalid dimensions, nonpositive repetitions or allocation failure: abort.
 * Manual version: free each row, then the array. GC version: collect after use.
 * A space is transparent; '_'/'=' backgrounds; '.'/'@' fills; '#' outline.
 */
void display(void);
char** reverse(char** fig);
char** join(char** left, char** right);   /* same height */
char** repeatH(char** fig, int n);
char** up(char** top, char** bottom);     /* same width */
char** repeatV(char** fig, int n);
char** superImpose(char** top, char** bottom); /* same size; space transparent */
char** flipV(char** fig); /* top <-> bottom */
char** flipH(char** fig); /* left <-> right */
char** rotateL(char** fig); /* 90 degrees counterclockwise */
char** rotateR(char** fig); /* 90 degrees clockwise */
void interpreter(char** fig);
#endif
