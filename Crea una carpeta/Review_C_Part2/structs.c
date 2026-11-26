/*Create structs for insects with name, number of legs and
size in millimeters.
Write a function that makes two insects fight and print the
winner.
The insect with most legs always wins; if they have the
same number of legs, the bigger wins.*/


#include <stdio.h>
#include <string.h>

struct insecte {
    char nom[50];
    int cames;
    float tamany;
};

void lluita(struct insecte i1, struct insecte i2) {
    if (i1.cames > i2.cames) {
        printf("Guanyador: %s\n", i1.nom);
    }
    else if (i2.cames > i1.cames) {
        printf("Guanyador: %s\n", i2.nom);
    }
    else {
        if (i1.tamany > i2.tamany) {
            printf("Guanyador: %s\n", i1.nom);
        }
        else if (i2.tamany > i1.tamany) {
            printf("Guanyador: %s\n", i2.nom);
        }
        else {
            printf("És un empat\n");
        }
    }
}

int ej1() {
    struct insecte i1 = { "Pol", 500, 5000 };
    struct insecte i2 = { "Gabriel", 400, 4000 };
    lluita(i1, i2);
}