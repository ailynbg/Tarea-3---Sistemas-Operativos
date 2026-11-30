#include <stdio.h>   
#include <stdlib.h>
#include <string.h>

int main(void)
{
    int discoMB, bloqueKB;
    char mecanismo[20];
    int minimoKB, maximoKB;

    printf("Tamaño del disco en MB: ");
    scanf("%d", &discoMB);
    printf("Tamaño de cada bloque en KB: ");
    scanf("%d", &bloqueKB);
    
    printf("Elige un mecanismo (contigua, enlazada o indexada): ");
    scanf("%19s", mecanismo);

    if (strcmp(mecanismo, "contigua") != 0 && strcmp(mecanismo, "enlazada") != 0 &&strcmp(mecanismo,"indexada") != 0) {
        printf("Escribe contigua, enlazada o indexada en minúsculas.\n");
        return 1;
    }
    printf("Tamaño mínimo de archivo en KB(rango): ");
    scanf("%d", &minimoKB);

    printf("Tamaño máximo de archivo en KB(rango): ");
    scanf("%d", &maximoKB);

    long long discoKB = (long long)discoMB * 1024;
    long long totalBloques = discoKB / bloqueKB;

    if (totalBloques == 0) {
        printf("El disco es demasiado pequeño para contener un bloque.\n");
        return 1;
    }

    char *disco = calloc(totalBloques, sizeof(char));

    if (disco == NULL) {
        printf("No hay memoria suficiente para representar el disco.\n");
        return 1;
    }

    printf("\nDisco preparado con %lld bloques de %d KB.\n",
           totalBloques, bloqueKB);
    printf("Bloques libres: %lld | Bloques ocupados: 0\n", totalBloques);
    printf("Rango de archivos: %d a %d KB.\n", minimoKB, maximoKB);

    free(disco); 
    return 0;
}
