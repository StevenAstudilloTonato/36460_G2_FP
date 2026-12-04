#include <stdio.h>
#include <string.h>

#define MAX_REPUESTOS 100

typedef struct {
    char codigo[20];
    char ubicacion[30];
    int stock;
    char descripcion[100];
    int estado;
} Repuesto;
void ingresarRepuesto(Repuesto tabla[], int *total);

int main(void) {
    Repuesto inventario[MAX_REPUESTOS] = {0};
    int opcion = 0;
    int continuar = 1;
    int totalRepuestos = 0;

    while (continuar) {
        printf("\n================================================================================\n");
        printf("| %-76s |\n", "BIENVENIDO - SISTEMA DE INVENTARIO DE REPUESTOS");
        printf("| %-57s Activos: %3d / %-3d |\n",
               "Control de Bodega", totalRepuestos, MAX_REPUESTOS);
        printf("================================================================================\n");
''
        printf("| %-76s |\n", "MENU PRINCIPAL:");
        printf("|   %-74s |\n", "[1] Ingresar nuevo producto");
        printf("|   %-74s |\n", "[2] Borrar producto");
        printf("|   %-74s |\n", "[3] Buscar producto");
        printf("|   %-74s |\n", "[4] Mostrar todos los repuestos");
        printf("|   %-74s |\n", "[5] Salida");
        printf("================================================================================\n");

        printf("  Seleccione una opcion (1-5): ");
        scanf("%d", &opcion);
        getchar();

        switch (opcion) {
            case 1:
                ingresarRepuesto(inventario, &totalRepuestos);
                break;

            case 2:
                break;

            case 3:
                break;

            case 4:
                break;

            case 5:
                continuar = 0;
                break;

            default:
                printf("\n Opcion no valida. Intente del 1 al 5.\n");
                break;
        }
    }

    return 0;
}

void ingresarRepuesto(Repuesto tabla[], int *total) {
    if (*total >= MAX_REPUESTOS) {
        printf("\n  Maximo de repuestos alcanzado (%d/%d).\n", *total, MAX_REPUESTOS);
        return;
    }

    int indice = -1;
    for (int i = 0; i < MAX_REPUESTOS; i++) {
        if (tabla[i].estado == 0) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        printf("\n  No hay espacio disponible en la tabla.\n");
        return;
    }

    printf("\n--- INGRESAR NUEVO REPUESTO ---\n");

    printf("  Codigo del repuesto: ");
    fgets(tabla[indice].codigo, sizeof(tabla[indice].codigo), stdin);
    tabla[indice].codigo[strcspn(tabla[indice].codigo, "\n")] = '\0';

    printf("  Ubicacion en estanteria: ");
    fgets(tabla[indice].ubicacion, sizeof(tabla[indice].ubicacion), stdin);
    tabla[indice].ubicacion[strcspn(tabla[indice].ubicacion, "\n")] = '\0';

    printf("  Stock: ");
    scanf("%d", &tabla[indice].stock);
    getchar();

    printf("  Descripcion (medidas o datos): ");
    fgets(tabla[indice].descripcion, sizeof(tabla[indice].descripcion), stdin);
    tabla[indice].descripcion[strcspn(tabla[indice].descripcion, "\n")] = '\0';

    tabla[indice].estado = 1;
    (*total)++;
    printf("\n  [OK] Repuesto guardado en la casilla %d (Total: %d/%d).\n",
           indice, *total, MAX_REPUESTOS);
}
