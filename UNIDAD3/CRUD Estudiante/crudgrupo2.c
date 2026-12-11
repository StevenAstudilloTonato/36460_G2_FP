#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define CARPETA "ESTUDIANTE_CRUD"
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"
#define MAX_ESTUDIANTES 500

/* RF01: Estructura Estudiante */
typedef struct
{
    char id[10];
    char apellidos[50];
    char nombres[50];
    char correo[80];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char estado[15];
} Estudiante;

/* Prototipos de funciones */
void crearCarpeta(void);
void limpiarPantalla(void);
void limpiarBuffer(void);
void leerTextoNoVacio(const char *mensaje, char destino[], int tam);

int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(const char *mensaje);
void calcularPromedio(Estudiante *e);

int parsearEstudiante(const char *linea, Estudiante *e);
int cargarEstudiantes(Estudiante lista[], int max);
int guardarTodosEstudiantes(Estudiante lista[], int total);
int buscarIndicePorID(Estudiante lista[], int total, const char id[]);
int existeIDEnArchivo(const char id[]);

void mostrarEncabezado(const char *titulo);
void imprimirEncabezadoTabla(void);
void imprimirFilaEstudiante(Estudiante e);
void imprimirPieTabla(void);
int menuPostOperacion(void);

int opcionRegistrarEstudiante(void);
int opcionListarEstudiantes(void);
int opcionBuscarEstudiante(void);
int opcionActualizarEstudiante(void);
int opcionEliminarEstudiante(void);

int main(void)
{
    int opcion;
    int ejecutar = 1;

#ifdef _WIN32
    system("mode con: cols=135 lines=38");
#endif

    crearCarpeta();

    while (ejecutar)
    {
        limpiarPantalla();
        printf("+======================================================================+\n");
        printf("|         UNIVERSIDAD DE LAS FUERZAS ARMADAS - ESPE                    |\n");
        printf("|         SISTEMA DE GESTION ACADEMICA DE ESTUDIANTES (CRUD)           |\n");
        printf("+======================================================================+\n");
        printf("|                                                                      |\n");
        printf("|   [1] Registrar nuevo estudiante                                     |\n");
        printf("|   [2] Mostrar lista completa de estudiantes (Tabla)                  |\n");
        printf("|   [3] Buscar estudiante por ID                                       |\n");
        printf("|   [4] Actualizar datos de un estudiante                              |\n");
        printf("|   [5] Eliminar estudiante por ID                                     |\n");
        printf("|   [6] Salir del programa                                             |\n");
        printf("|                                                                      |\n");
        printf("+======================================================================+\n");
        printf("  Seleccione una opcion (1-6): ");

        if (scanf("%d", &opcion) != 1)
        {
            limpiarBuffer();
            opcion = 0;
        }
        else
        {
            limpiarBuffer();
        }

        switch (opcion)
        {
            case 1:
                ejecutar = opcionRegistrarEstudiante();
                break;
            case 2:
                ejecutar = opcionListarEstudiantes();
                break;
            case 3:
                ejecutar = opcionBuscarEstudiante();
                break;
            case 4:
                ejecutar = opcionActualizarEstudiante();
                break;
            case 5:
                ejecutar = opcionEliminarEstudiante();
                break;
            case 6:
                ejecutar = 0;
                break;
            default:
                printf("\n  [ERROR] Opcion no valida. Debe ingresar un numero entre 1 y 6.\n");
                printf("  Presione ENTER para intentar nuevamente...");
                getchar();
                break;
        }
    }

    limpiarPantalla();
    printf("+======================================================================+\n");
    printf("|      Gracias por usar el Sistema de Gestion Academica ESPE.          |\n");
    printf("|      Programa finalizado correctamente.                              |\n");
    printf("+======================================================================+\n");

    return 0;
}

/* ================= UTILIDADES DE SISTEMA Y ENTRADA ================= */

void crearCarpeta(void)
{
    _mkdir(CARPETA);
}

void limpiarPantalla(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void leerTextoNoVacio(const char *mensaje, char destino[], int tam)
{
    int i;
    do
    {
        printf("%s", mensaje);
        fgets(destino, tam, stdin);
        destino[strcspn(destino, "\r\n")] = '\0';

        /* Evitar caracteres '|' que alteren el delimitador del archivo */
        for (i = 0; destino[i] != '\0'; i++)
        {
            if (destino[i] == '|')
                destino[i] = '-';
        }

        if (strlen(destino) == 0)
            printf("  [ERROR] Este campo no puede quedar vacio.\n");
    } while (strlen(destino) == 0);
}

/* ================= VALIDACIONES Y CALCULOS (RF02 - RF06) ================= */

int validarID(char id[])
{
    int i;
    if (strlen(id) != 9)
        return 0;
    if (id[0] != 'L' && id[0] != 'l')
        return 0;
    for (i = 1; i < 9; i++)
    {
        if (!isdigit((unsigned char)id[i]))
            return 0;
    }
    id[0] = 'L';
    return 1;
}

int validarCorreo(char correo[])
{
    char dominio[] = "@espe.edu.ec";
    int lc = (int)strlen(correo);
    int ld = (int)strlen(dominio);
    if (lc <= ld)
        return 0;
    return strcmp(correo + lc - ld, dominio) == 0;
}

float ingresarNota(const char *mensaje)
{
    float nota;
    do
    {
        printf("%s", mensaje);
        if (scanf("%f", &nota) != 1)
        {
            limpiarBuffer();
            nota = -1.0f;
        }
        else
        {
            limpiarBuffer();
        }

        if (nota < 0.0f || nota > 20.0f)
            printf("  [ERROR] La nota debe estar entre 0 y 20.\n");
    } while (nota < 0.0f || nota > 20.0f);
    return nota;
}

void calcularPromedio(Estudiante *e)
{
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0f;
    if (e->promedio >= 14.0f)
        strcpy(e->estado, "APROBADO");
    else
        strcpy(e->estado, "NO APROBADO");
}

/* ================= PERSISTENCIA EN ARCHIVO (RF07 - RF08) ================= */

int parsearEstudiante(const char *linea, Estudiante *e)
{
    char buffer[300];
    strncpy(buffer, linea, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    buffer[strcspn(buffer, "\r\n")] = '\0';

    if (strlen(buffer) == 0)
        return 0;

    int campos = sscanf(buffer, "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]",
                        e->id,
                        e->apellidos,
                        e->nombres,
                        e->correo,
                        &e->notaP1,
                        &e->notaP2,
                        &e->notaP3,
                        &e->promedio,
                        e->estado);
    return (campos == 9);
}

int cargarEstudiantes(Estudiante lista[], int max)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[300];
    int total = 0;

    if (archivo == NULL)
        return 0;

    while (fgets(linea, sizeof(linea), archivo) != NULL && total < max)
    {
        if (parsearEstudiante(linea, &lista[total]))
            total++;
    }

    fclose(archivo);
    return total;
}

int guardarTodosEstudiantes(Estudiante lista[], int total)
{
    FILE *archivo = fopen(ARCHIVO, "w");
    int i;

    if (archivo == NULL)
        return 0;

    for (i = 0; i < total; i++)
    {
        fprintf(archivo,
                "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
                lista[i].id,
                lista[i].apellidos,
                lista[i].nombres,
                lista[i].correo,
                lista[i].notaP1,
                lista[i].notaP2,
                lista[i].notaP3,
                lista[i].promedio,
                lista[i].estado);
    }

    fclose(archivo);
    return 1;
}

int buscarIndicePorID(Estudiante lista[], int total, const char id[])
{
    int i;
    for (i = 0; i < total; i++)
    {
        if (strcmp(lista[i].id, id) == 0)
            return i;
    }
    return -1;
}

int existeIDEnArchivo(const char id[])
{
    Estudiante lista[MAX_ESTUDIANTES];
    int total = cargarEstudiantes(lista, MAX_ESTUDIANTES);
    return (buscarIndicePorID(lista, total, id) != -1);
}

/* ================= DISENO DE INTERFAZ Y TABLAS ================= */

void mostrarEncabezado(const char *titulo)
{
    limpiarPantalla();
    printf("+======================================================================+\n");
    printf("|  %-66s  |\n", titulo);
    printf("+======================================================================+\n\n");
}

void imprimirEncabezadoTabla(void)
{
    printf("+-----------+--------------------+--------------------+--------------------------+-------+-------+-------+-------+-------------+\n");
    printf("| %-9s | %-18s | %-18s | %-24s | %5s | %5s | %5s | %5s | %-11s |\n",
           "ID", "APELLIDOS", "NOMBRES", "CORREO INSTITUCIONAL", "P1", "P2", "P3", "PROM", "ESTADO");
    printf("+-----------+--------------------+--------------------+--------------------------+-------+-------+-------+-------+-------------+\n");
}

void imprimirFilaEstudiante(Estudiante e)
{
    printf("| %-9s | %-18.18s | %-18.18s | %-24.24s | %5.2f | %5.2f | %5.2f | %5.2f | %-11s |\n",
           e.id,
           e.apellidos,
           e.nombres,
           e.correo,
           e.notaP1,
           e.notaP2,
           e.notaP3,
           e.promedio,
           e.estado);
}

void imprimirPieTabla(void)
{
    printf("+-----------+--------------------+--------------------+--------------------------+-------+-------+-------+-------+-------------+\n");
}

int menuPostOperacion(void)
{
    int op;
    printf("\n+--------------------------------------------------+\n");
    printf("|  Que desea hacer a continuacion?                 |\n");
    printf("|  [1] Regresar al menu principal                  |\n");
    printf("|  [2] Salir del programa                          |\n");
    printf("+--------------------------------------------------+\n");

    do
    {
        printf("  Seleccione una opcion (1-2): ");
        if (scanf("%d", &op) != 1)
        {
            limpiarBuffer();
            op = 0;
        }
        else
        {
            limpiarBuffer();
        }

        if (op != 1 && op != 2)
            printf("  [ERROR] Opcion invalida. Ingrese 1 o 2.\n");
    } while (op != 1 && op != 2);

    return (op == 1) ? 1 : 0;
}

/* ================= OPCIONES DEL MENU (1 A 5) ================= */

int opcionRegistrarEstudiante(void)
{
    FILE *archivo;
    Estudiante e;
    char bufferID[30];

    mostrarEncabezado("OPCION 1: REGISTRAR NUEVO ESTUDIANTE ESPE");

    /* Validacion de formato de ID (RF02) */
    do
    {
        printf("  Ingrese ID (Ej. L00007077): ");
        scanf("%29s", bufferID);
        limpiarBuffer();

        if (!validarID(bufferID))
            printf("  [ERROR] Formato de ID incorrecto. Debe iniciar con 'L' seguido de 8 digitos.\n");
    } while (!validarID(bufferID));

    strcpy(e.id, bufferID);

    /* Verificacion de ID duplicado antes de continuar */
    if (existeIDEnArchivo(e.id))
    {
        printf("\n+----------------------------------------------------------------------+\n");
        printf("|  [ADVERTENCIA] El ID %-9s ya fue ingresado y guardado antes.    |\n", e.id);
        printf("|  No se permiten registros duplicados en el sistema.                  |\n");
        printf("+----------------------------------------------------------------------+\n");
        return menuPostOperacion();
    }

    /* Ingreso de apellidos y nombres (RF03) */
    leerTextoNoVacio("  Ingrese apellidos           : ", e.apellidos, sizeof(e.apellidos));
    leerTextoNoVacio("  Ingrese nombres             : ", e.nombres, sizeof(e.nombres));

    /* Validacion de correo institucional (RF04) */
    do
    {
        leerTextoNoVacio("  Ingrese correo institucional: ", e.correo, sizeof(e.correo));
        if (!validarCorreo(e.correo))
            printf("  [ERROR] El correo debe finalizar en @espe.edu.ec\n");
    } while (!validarCorreo(e.correo));

    /* Ingreso y validacion de notas P1, P2 y P3 (RF05) */
    printf("\n  --- Ingreso de Calificaciones (0 a 20) ---\n");
    e.notaP1 = ingresarNota("  Ingrese Nota P1: ");
    e.notaP2 = ingresarNota("  Ingrese Nota P2: ");
    e.notaP3 = ingresarNota("  Ingrese Nota P3: ");

    /* Calculo de promedio y estado (RF06) */
    calcularPromedio(&e);

    /* Guardado en modo append sin borrar registros previos (RF07 - RF08) */
    archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL)
    {
        printf("\n  [ERROR] No se pudo abrir el archivo para guardar el registro.\n");
        return menuPostOperacion();
    }

    fprintf(archivo,
            "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
            e.id,
            e.apellidos,
            e.nombres,
            e.correo,
            e.notaP1,
            e.notaP2,
            e.notaP3,
            e.promedio,
            e.estado);
    fclose(archivo);

    printf("\n+--------------------------------------------------+\n");
    printf("|  RESUMEN ACADEMICO Y CONFIRMACION                |\n");
    printf("+--------------------------------------------------+\n");
    printf("  Promedio final : %.2f\n", e.promedio);
    printf("  Estado         : %s\n", e.estado);
    printf("  [OK] Registro guardado correctamente.\n");

    return menuPostOperacion();
}

int opcionListarEstudiantes(void)
{
    Estudiante lista[MAX_ESTUDIANTES];
    int total = cargarEstudiantes(lista, MAX_ESTUDIANTES);
    int i;

    mostrarEncabezado("OPCION 2: LISTA COMPLETA DE ESTUDIANTES REGISTRADOS");

    if (total == 0)
    {
        printf("  [AVISO] Aun no existen estudiantes registrados en el archivo.\n");
        return menuPostOperacion();
    }

    imprimirEncabezadoTabla();
    for (i = 0; i < total; i++)
    {
        imprimirFilaEstudiante(lista[i]);
    }
    imprimirPieTabla();
    printf("  Total de estudiantes registrados: %d\n", total);

    return menuPostOperacion();
}

int opcionBuscarEstudiante(void)
{
    Estudiante lista[MAX_ESTUDIANTES];
    int total = cargarEstudiantes(lista, MAX_ESTUDIANTES);
    char idBuscar[30];
    int idx;

    mostrarEncabezado("OPCION 3: BUSCAR ESTUDIANTE POR ID");

    do
    {
        printf("  Ingrese el ID del estudiante a buscar (Ej. L00007077): ");
        scanf("%29s", idBuscar);
        limpiarBuffer();

        if (!validarID(idBuscar))
            printf("  [ERROR] Formato de ID incorrecto. Debe iniciar con 'L' seguido de 8 digitos.\n");
    } while (!validarID(idBuscar));

    idx = buscarIndicePorID(lista, total, idBuscar);

    if (idx == -1)
    {
        printf("\n  [AVISO] No se encontro ningun estudiante registrado con el ID %s.\n", idBuscar);
    }
    else
    {
        printf("\n  [OK] Estudiante encontrado:\n\n");
        imprimirEncabezadoTabla();
        imprimirFilaEstudiante(lista[idx]);
        imprimirPieTabla();
    }

    return menuPostOperacion();
}

int opcionActualizarEstudiante(void)
{
    Estudiante lista[MAX_ESTUDIANTES];
    int total = cargarEstudiantes(lista, MAX_ESTUDIANTES);
    char idBuscar[30];
    int idx;

    mostrarEncabezado("OPCION 4: ACTUALIZAR DATOS DE ESTUDIANTE");

    do
    {
        printf("  Ingrese el ID del estudiante a actualizar (Ej. L00007077): ");
        scanf("%29s", idBuscar);
        limpiarBuffer();

        if (!validarID(idBuscar))
            printf("  [ERROR] Formato de ID incorrecto. Debe iniciar con 'L' seguido de 8 digitos.\n");
    } while (!validarID(idBuscar));

    idx = buscarIndicePorID(lista, total, idBuscar);

    if (idx == -1)
    {
        printf("\n  [AVISO] No se encontro ningun estudiante registrado con el ID %s.\n", idBuscar);
        return menuPostOperacion();
    }

    printf("\n  Datos actuales del estudiante:\n\n");
    imprimirEncabezadoTabla();
    imprimirFilaEstudiante(lista[idx]);
    imprimirPieTabla();

    printf("\n  --- Ingrese los nuevos datos (se mantienen las validaciones ESPE) ---\n");
    leerTextoNoVacio("  Nuevos apellidos           : ", lista[idx].apellidos, sizeof(lista[idx].apellidos));
    leerTextoNoVacio("  Nuevos nombres             : ", lista[idx].nombres, sizeof(lista[idx].nombres));

    do
    {
        leerTextoNoVacio("  Nuevo correo institucional : ", lista[idx].correo, sizeof(lista[idx].correo));
        if (!validarCorreo(lista[idx].correo))
            printf("  [ERROR] El correo debe finalizar en @espe.edu.ec\n");
    } while (!validarCorreo(lista[idx].correo));

    lista[idx].notaP1 = ingresarNota("  Nueva Nota P1 (0 - 20)     : ");
    lista[idx].notaP2 = ingresarNota("  Nueva Nota P2 (0 - 20)     : ");
    lista[idx].notaP3 = ingresarNota("  Nueva Nota P3 (0 - 20)     : ");

    calcularPromedio(&lista[idx]);

    if (guardarTodosEstudiantes(lista, total))
    {
        printf("\n  [OK] Los datos del estudiante %s se han actualizado correctamente.\n\n", lista[idx].id);
        imprimirEncabezadoTabla();
        imprimirFilaEstudiante(lista[idx]);
        imprimirPieTabla();
    }
    else
    {
        printf("\n  [ERROR] No se pudieron guardar los cambios en el archivo.\n");
    }

    return menuPostOperacion();
}

int opcionEliminarEstudiante(void)
{
    Estudiante lista[MAX_ESTUDIANTES];
    int total = cargarEstudiantes(lista, MAX_ESTUDIANTES);
    char idBuscar[30];
    char confirmar;
    int idx, j;

    mostrarEncabezado("OPCION 5: ELIMINAR ESTUDIANTE POR ID");

    do
    {
        printf("  Ingrese el ID del estudiante a eliminar (Ej. L00007077): ");
        scanf("%29s", idBuscar);
        limpiarBuffer();

        if (!validarID(idBuscar))
            printf("  [ERROR] Formato de ID incorrecto. Debe iniciar con 'L' seguido de 8 digitos.\n");
    } while (!validarID(idBuscar));

    idx = buscarIndicePorID(lista, total, idBuscar);

    if (idx == -1)
    {
        printf("\n  [AVISO] No se encontro ningun estudiante registrado con el ID %s.\n", idBuscar);
        return menuPostOperacion();
    }

    printf("\n  Registro encontrado para eliminar:\n\n");
    imprimirEncabezadoTabla();
    imprimirFilaEstudiante(lista[idx]);
    imprimirPieTabla();

    printf("\n  Esta seguro de que desea borrar este estudiante? (S/N): ");
    scanf(" %c", &confirmar);
    limpiarBuffer();

    if (confirmar == 'S' || confirmar == 's')
    {
        for (j = idx; j < total - 1; j++)
        {
            lista[j] = lista[j + 1];
        }
        total--;

        if (guardarTodosEstudiantes(lista, total))
            printf("\n  [OK] Estudiante borrado correctamente.\n");
        else
            printf("\n  [ERROR] Ocurrio un problema al actualizar el archivo.\n");
    }
    else
    {
        printf("\n  [AVISO] Operacion cancelada. El estudiante no fue eliminado.\n");
    }

    return menuPostOperacion();
}
