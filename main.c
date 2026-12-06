/*
 * Multi-Variable Polynomial Operation System
 * ------------------------------------------
 * DSA Concepts : 2D Array, Polynomial Representation, Polynomial Addition
 * Language     : C
 *
 * Representation:
 *   Each polynomial is stored in a 2D array. Every ROW is one TERM.
 *
 *   Column 0 -> coefficient
 *   Column 1 -> power of x
 *   Column 2 -> power of y
 *   Column 3 -> power of z
 *
 *   Example: 5x^2y + 3xz^2 - 7
 *      | coeff | x | y | z |
 *      |   5   | 2 | 1 | 0 |
 *      |   3   | 1 | 0 | 2 |
 *      |  -7   | 0 | 0 | 0 |
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_TERMS 50
#define NUM_VARS  3
#define COLS      (NUM_VARS + 1)   /* coefficient + one column per variable */

static const char VAR_NAMES[NUM_VARS] = {'x', 'y', 'z'};

typedef struct {
    int data[MAX_TERMS][COLS];     /* 2D array: rows = terms */
    int terms;                     /* number of terms currently stored */
} Polynomial;

/* ---------- Basic helpers ---------- */

void initPolynomial(Polynomial *p) {
    p->terms = 0;
}

/* Returns the row index of a term having the same powers, or -1 if none */
int findLikeTerm(const Polynomial *p, const int term[COLS]) {
    for (int i = 0; i < p->terms; i++) {
        int same = 1;
        for (int j = 1; j < COLS; j++) {
            if (p->data[i][j] != term[j]) {
                same = 0;
                break;
            }
        }
        if (same) return i;
    }
    return -1;
}

/* Adds a term; if a like term already exists, coefficients are combined */
int addTerm(Polynomial *p, const int term[COLS]) {
    int idx = findLikeTerm(p, term);
    if (idx != -1) {
        p->data[idx][0] += term[0];
        return 1;
    }
    if (p->terms >= MAX_TERMS) {
        printf("Error: polynomial is full (max %d terms).\n", MAX_TERMS);
        return 0;
    }
    for (int j = 0; j < COLS; j++) {
        p->data[p->terms][j] = term[j];
    }
    p->terms++;
    return 1;
}

/* Remove terms whose coefficient became 0 */
void removeZeroTerms(Polynomial *p) {
    int k = 0;
    for (int i = 0; i < p->terms; i++) {
        if (p->data[i][0] != 0) {
            if (k != i) {
                for (int j = 0; j < COLS; j++) {
                    p->data[k][j] = p->data[i][j];
                }
            }
            k++;
        }
    }
    p->terms = k;
}

/* Returns 1 if row a should come before row b (higher powers first: x, then y, then z) */
int comesBefore(const int a[COLS], const int b[COLS]) {
    for (int j = 1; j < COLS; j++) {
        if (a[j] != b[j]) return a[j] > b[j];
    }
    return 0;
}

/* Bubble sort on rows (descending by powers) */
void sortPolynomial(Polynomial *p) {
    for (int i = 0; i < p->terms - 1; i++) {
        for (int j = 0; j < p->terms - i - 1; j++) {
            if (comesBefore(p->data[j + 1], p->data[j])) {
                for (int c = 0; c < COLS; c++) {
                    int tmp = p->data[j][c];
                    p->data[j][c] = p->data[j + 1][c];
                    p->data[j + 1][c] = tmp;
                }
            }
        }
    }
}

/* ---------- Input / Output ---------- */

void inputPolynomial(Polynomial *p, const char *name) {
    int n;
    initPolynomial(p);

    printf("\nEnter number of terms in %s (1-%d): ", name, MAX_TERMS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_TERMS) {
        printf("Invalid number of terms.\n");
        while (getchar() != '\n');   /* clear bad input */
        return;
    }

    for (int i = 0; i < n; i++) {
        int term[COLS];
        printf("\nTerm %d:\n", i + 1);
        printf("  Coefficient : ");
        scanf("%d", &term[0]);
        for (int v = 0; v < NUM_VARS; v++) {
            do {
                printf("  Power of %c  : ", VAR_NAMES[v]);
                scanf("%d", &term[v + 1]);
                if (term[v + 1] < 0) {
                    printf("  Power cannot be negative. Try again.\n");
                }
            } while (term[v + 1] < 0);
        }
        addTerm(p, term);
    }

    removeZeroTerms(p);
    sortPolynomial(p);
}

void displayPolynomial(const Polynomial *p) {
    if (p->terms == 0) {
        printf("0\n");
        return;
    }

    for (int i = 0; i < p->terms; i++) {
        int coeff = p->data[i][0];
        int absCoeff = coeff < 0 ? -coeff : coeff;

        int hasVariable = 0;
        for (int j = 1; j < COLS; j++) {
            if (p->data[i][j] > 0) hasVariable = 1;
        }

        /* sign */
        if (i == 0) {
            if (coeff < 0) printf("-");
        } else {
            printf(coeff < 0 ? " - " : " + ");
        }

        /* coefficient (hide a coefficient of 1 when variables follow) */
        if (absCoeff != 1 || !hasVariable) {
            printf("%d", absCoeff);
        }

        /* variables */
        for (int v = 0; v < NUM_VARS; v++) {
            int power = p->data[i][v + 1];
            if (power == 1) {
                printf("%c", VAR_NAMES[v]);
            } else if (power > 1) {
                printf("%c^%d", VAR_NAMES[v], power);
            }
        }
    }
    printf("\n");
}

/* Prints the 2D array form of the polynomial */
void displayTable(const Polynomial *p) {
    printf("  +-------+---+---+---+\n");
    printf("  | Coeff | x | y | z |\n");
    printf("  +-------+---+---+---+\n");
    for (int i = 0; i < p->terms; i++) {
        printf("  | %5d | %d | %d | %d |\n",
               p->data[i][0], p->data[i][1], p->data[i][2], p->data[i][3]);
    }
    printf("  +-------+---+---+---+\n");
}

/* ---------- Polynomial Addition ---------- */

Polynomial addPolynomials(const Polynomial *a, const Polynomial *b) {
    Polynomial result;
    initPolynomial(&result);

    for (int i = 0; i < a->terms; i++) addTerm(&result, a->data[i]);
    for (int i = 0; i < b->terms; i++) addTerm(&result, b->data[i]);

    removeZeroTerms(&result);
    sortPolynomial(&result);
    return result;
}

/* ---------- Menu ---------- */

void printMenu(void) {
    printf("\n========================================\n");
    printf("  MULTI-VARIABLE POLYNOMIAL SYSTEM\n");
    printf("========================================\n");
    printf("  1. Enter Polynomial 1\n");
    printf("  2. Enter Polynomial 2\n");
    printf("  3. Display Polynomials\n");
    printf("  4. Add Polynomials (P1 + P2)\n");
    printf("  5. Exit\n");
    printf("----------------------------------------\n");
    printf("  Choice: ");
}

int main(void) {
    Polynomial p1, p2, sum;
    int choice;

    initPolynomial(&p1);
    initPolynomial(&p2);

    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                inputPolynomial(&p1, "Polynomial 1");
                break;
            case 2:
                inputPolynomial(&p2, "Polynomial 2");
                break;
            case 3:
                printf("\nP1 = ");
                displayPolynomial(&p1);
                displayTable(&p1);
                printf("\nP2 = ");
                displayPolynomial(&p2);
                displayTable(&p2);
                break;
            case 4:
                if (p1.terms == 0 || p2.terms == 0) {
                    printf("\nPlease enter both polynomials first.\n");
                    break;
                }
                sum = addPolynomials(&p1, &p2);
                printf("\nP1      = ");
                displayPolynomial(&p1);
                printf("P2      = ");
                displayPolynomial(&p2);
                printf("P1 + P2 = ");
                displayPolynomial(&sum);
                printf("\nResult in 2D array form:\n");
                displayTable(&sum);
                break;
            case 5:
                printf("\nThank you! Exiting...\n");
                break;
            default:
                printf("\nInvalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
