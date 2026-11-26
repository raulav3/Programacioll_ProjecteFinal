/*You will write a program to manage coffee machines. A coffee machine has three
variables: the amount of coffee capsules left in the machine, the price of a coffee,
and a counter with the number of times it was used.
Write two functions:
- one to recharge the capsules with a given number of capsules
- another one to make coffee, which will decrease the capsules left and
increase the use counter.
- If there are zero capsules, it won’t make coffee*/

#include <stdio.h>
#include <string.h>

struct maquina_cafe {
    int quantitat;
    float preu;
    int numero_us;
};


struct maquina_cafe recarregar(struct maquina_cafe m, int c) {
    m.quantitat += c;
    return m;
}

struct maquina_cafe fer_cafe(struct maquina_cafe m) {
   
    if (m.quantitat > 0) {
        m.quantitat--;
        m.numero_us++;
        printf("Cafe fet Queden %d capsules. (Usos totals: %d)\n", m.quantitat, m.numero_us);
    }
    else {
        printf("No es pot fer cafe: no queden capsules.\n");
    }
    return m;
}

int main() {
    
    struct maquina_cafe m = { 2, 1.20, 0 };

    
    m = fer_cafe(m);
    m = fer_cafe(m);
    m = fer_cafe(m); 

    m = recarregar(m, 5); 
    m = fer_cafe(m);      
}
/*Primer he creat un struct per tenir junts les tres coses de la màquina: les càpsules, el preu i els usos.
Després he fet la funció de recarregar, que l'únic que fa és sumar a les càpsules que ja tenim les noves que li diem, i et retorna la màquina actualitzada. A més de l'altra funció de fer_cafe
, ell planteja un si és simple: si quedin càpsules (o sigui, més de zero), en treu una, suma un ús al comptador i diu que el cafè està fet; però si no en queden, no deixa fer-ne i salta l'avís.

Al final, al main, creo la màquina amb unes quantes càpsules per provar-ho, intento fer cafès fins que s'acabin per veure que salta l'avis quan arribem a zero, després la recarregues amb la funció i comproves que torna a funcionar.»*/