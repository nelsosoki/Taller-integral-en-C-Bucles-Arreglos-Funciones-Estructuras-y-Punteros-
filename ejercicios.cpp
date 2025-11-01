// Ejercicio 1: Estadísticas básicas de un arreglo

#include <stdio.h>
#include <stdlib.h>

void leer_arreglo(int *a, size_t n) {
    printf("Ingrese %zu números enteros separados por espacio:\n", n);
    for (size_t i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            printf("Error: entrada no válida.\n");
            exit(1);
        }
    }
}

void min_max_prom(const int *a, size_t n, int *minv, int *maxv, double *prom) {
    *minv = *maxv = a[0];
    long long suma = 0;
    for (const int *p = a; p < a + n; p++) {
        if (*p < *minv) *minv = *p;
        if (*p > *maxv) *maxv = *p;
        suma += *p;
    }
    *prom = (double)suma / n;
}

int main() {
    size_t n;
    printf("Ejercicio 1: Estadísticas básicas de un arreglo\n\n");
    printf("Ingrese la cantidad de elementos del arreglo: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        printf("Error: debe ingresar un número entero positivo.\n");
        return 1;
    }

    int *a = (int *)malloc(n * sizeof(int));
    if (!a) {
        printf("Error: no se pudo asignar memoria.\n");
        return 1;
    }

    leer_arreglo(a, n);

    int minv, maxv;
    double prom;
    min_max_prom(a, n, &minv, &maxv, &prom);

    printf("\nResultados:\n");
    printf("Mínimo = %d\n", minv);
    printf("Máximo = %d\n", maxv);
    printf("Promedio = %.2f\n", prom);

    free(a);
    return 0;
}


// Ejercicio 2: Rotación circular de un arreglo

#include <stdio.h>
#include <stdlib.h>

void reverse(int *a, size_t i, size_t j) {
    while (i < j) {
        int tmp = a[i];
        a[i++] = a[j];
        a[j--] = tmp;
    }
}

void rotar_derecha(int *a, size_t n, size_t k) {
    if (n == 0) return;
    k %= n;
    reverse(a, 0, n - 1);
    reverse(a, 0, k - 1);
    reverse(a, k, n - 1);
}

int main() {
    printf("Ejercicio 2: Rotación circular de un arreglo\n\n");

    size_t n, k;
    printf("Ingrese el tamaño del arreglo: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        printf("Error: debe ingresar un número positivo.\n");
        return 1;
    }

    int *a = (int *)malloc(n * sizeof(int));
    if (!a) {
        printf("Error: no se pudo asignar memoria.\n");
        return 1;
    }

    printf("Ingrese %zu enteros separados por espacio:\n", n);
    for (size_t i = 0; i < n; i++) scanf("%d", &a[i]);

    printf("Ingrese el número de posiciones a rotar hacia la derecha: ");
    scanf("%zu", &k);

    rotar_derecha(a, n, k);

    printf("Arreglo resultante:\n");
    for (size_t i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");

    free(a);
    return 0;
}


// Ejercicio 3: Normalizar cadenas
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

size_t normalizar_espacios(const char *in, char *out, size_t outcap) {
    const char *src = in;
    char *dst = out;
    int espacio_prev = 0;

    // Saltar espacios iniciales
    while (*src && isspace((unsigned char)*src)) src++;

    while (*src && (size_t)(dst - out) < outcap - 1) {
        if (isspace((unsigned char)*src)) {
            if (!espacio_prev) { // agregar un solo espacio
                *dst++ = ' ';
                espacio_prev = 1;
            }
        } else {
            *dst++ = *src;
            espacio_prev = 0;
        }
        src++;
    }

    // Quitar espacio final si existe
    if (dst > out && *(dst - 1) == ' ') dst--;

    *dst = '\0';
    return dst - out; // longitud
}

int main() {
    char linea[MAX_LEN + 1];
    char normalizada[MAX_LEN + 1];

    printf("Ingrese una línea de texto:\n");
    if (!fgets(linea, sizeof(linea), stdin)) {
        printf("Error al leer la línea.\n");
        return 1;
    }

    // Quitar salto de línea si lo hay
    size_t len = strlen(linea);
    if (len > 0 && linea[len - 1] == '\n') linea[len - 1] = '\0';

    size_t nueva_len = normalizar_espacios(linea, normalizada, sizeof(normalizada));

    printf("Texto normalizado: \"%s\"\n", normalizada);
    printf("Longitud: %zu\n", nueva_len);

    return 0;
}


// Ejercicio 4: Matriz - sumas por filas y columnas
#include <stdio.h>
#include <stdlib.h>

int **mat_crear(size_t m, size_t n) {
    int **A = malloc(m * sizeof(int *));
    if (!A) return NULL;

    for (size_t i = 0; i < m; i++) {
        A[i] = malloc(n * sizeof(int));
        if (!A[i]) {
            for (size_t j = 0; j < i; j++) free(A[j]);
            free(A);
            return NULL;
        }
    }
    return A;
}

void mat_destruir(int **A, size_t m) {
    for (size_t i = 0; i < m; i++) free(A[i]);
    free(A);
}

void mat_datos(int **A, size_t m, size_t n) {
    printf("Ingrese los elementos de la matriz (%zux%zu) separados por espacio:\n", m, n);
    for (size_t i = 0; i < m; i++)
        for (size_t j = 0; j < n; j++)
            if (scanf("%d", &A[i][j]) != 1) {
                printf("Entrada inválida.\n");
                exit(1);
            }
}

void mat_sumas(int **A, size_t m, size_t n, int *sumF, int *sumC) {
    // Inicializar sumas
    for (size_t i = 0; i < m; i++) sumF[i] = 0;
    for (size_t j = 0; j < n; j++) sumC[j] = 0;

    // Calcular sumas
    for (size_t i = 0; i < m; i++) {
        for (size_t j = 0; j < n; j++) {
            sumF[i] += A[i][j];
            sumC[j] += A[i][j];
        }
    }
}

int main() {
    size_t m, n;
    printf("Ingrese el número de filas: ");
    if (scanf("%zu", &m) != 1 || m == 0) {
        printf("Entrada inválida.\n");
        return 1;
    }

    printf("Ingrese el número de columnas: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        printf("Entrada inválida.\n");
        return 1;
    }

    int **mat = mat_crear(m, n);
    if (!mat) {
        printf("Error de memoria.\n");
        return 1;
    }

    mat_datos(mat, m, n);

    int *sumF = malloc(m * sizeof(int));
    int *sumC = malloc(n * sizeof(int));
    if (!sumF || !sumC) {
        printf("Error de memoria.\n");
        mat_destruir(mat, m);
        free(sumF);
        free(sumC);
        return 1;
    }

    mat_sumas(mat, m, n, sumF, sumC);

    printf("Suma por filas: ");
    for (size_t i = 0; i < m; i++) printf("%d ", sumF[i]);
    printf("\nSuma por columnas: ");
    for (size_t j = 0; j < n; j++) printf("%d ", sumC[j]);
    printf("\n");

    mat_destruir(mat, m);
    free(sumF);
    free(sumC);

    return 0;
}


// Ejercicio 5: Registro de estudiantes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nombre[40];
    int edad;
    double promedio;
} Estudiante;

int cmp_prom_desc(const void *a, const void *b) {
    double diff = ((Estudiante *)b)->promedio - ((Estudiante *)a)->promedio;
    if (diff > 0) return 1;
    else if (diff < 0) return -1;
    return 0;
}

int buscar_nombre(Estudiante *v, size_t n, const char *clave) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(v[i].nombre, clave) == 0)
            return i;
    }
    return -1;
}

int main() {
    size_t n;
    printf("Ingrese el número de estudiantes: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        printf("Entrada inválida.\n");
        return 1;
    }

    Estudiante *v = malloc(n * sizeof(Estudiante));
    if (!v) {
        printf("Error de memoria.\n");
        return 1;
    }

    // Limpiar buffer antes de leer cadenas
    getchar();

    for (size_t i = 0; i < n; i++) {
        printf("Estudiante %zu:\n", i + 1);
        printf("Nombre: ");
        fgets(v[i].nombre, 40, stdin);
        // Quitar salto de línea si existe
        size_t len = strlen(v[i].nombre);
        if (len > 0 && v[i].nombre[len - 1] == '\n') v[i].nombre[len - 1] = '\0';

        printf("Edad: ");
        if (scanf("%d", &v[i].edad) != 1) {
            printf("Entrada inválida.\n");
            free(v);
            return 1;
        }

        printf("Promedio: ");
        if (scanf("%lf", &v[i].promedio) != 1) {
            printf("Entrada inválida.\n");
            free(v);
            return 1;
        }

        getchar(); // limpiar buffer antes de la próxima lectura
    }

    // Ordenar por promedio descendente
    qsort(v, n, sizeof(Estudiante), cmp_prom_desc);

    printf("\n--- Top 3 estudiantes por promedio ---\n");
    for (size_t i = 0; i < n && i < 3; i++) {
        printf("%s, Edad: %d, Promedio: %.2f\n", v[i].nombre, v[i].edad, v[i].promedio);
    }

    // Búsqueda por nombre
    char clave[40];
    printf("\nIngrese un nombre para buscar: ");
    fgets(clave, 40, stdin);
    size_t len = strlen(clave);
    if (len > 0 && clave[len - 1] == '\n') clave[len - 1] = '\0';

    int idx = buscar_nombre(v, n, clave);
    if (idx != -1) {
        printf("Estudiante encontrado: %s, Edad: %d, Promedio: %.2f\n",
               v[idx].nombre, v[idx].edad, v[idx].promedio);
    } else {
        printf("Estudiante no encontrado.\n");
    }

    free(v);
    return 0;
}


// Ejercicio 6: Lista dinámica simple
#include <stdio.h>
#include <stdlib.h>
#include <string.h>  // <-- necesario para strcmp

typedef struct Nodo {
    int x;
    struct Nodo *sig;
} Nodo;

// Agregar al frente
void push_front(Nodo **head, int val) {
    Nodo *nuevo = malloc(sizeof(Nodo));
    if (!nuevo) {
        printf("Error de memoria.\n");
        exit(1);
    }
    nuevo->x = val;
    nuevo->sig = *head;
    *head = nuevo;
}

// Agregar al final
void push_back(Nodo **head, int val) {
    Nodo *nuevo = malloc(sizeof(Nodo));
    if (!nuevo) {
        printf("Error de memoria.\n");
        exit(1);
    }
    nuevo->x = val;
    nuevo->sig = NULL;

    if (!*head) {
        *head = nuevo;
    } else {
        Nodo *ptr = *head;
        while (ptr->sig) ptr = ptr->sig;
        ptr->sig = nuevo;
    }
}

// Eliminar del frente
void pop_front(Nodo **head) {
    if (!*head) return;
    Nodo *tmp = *head;
    *head = (*head)->sig;
    free(tmp);
}

// Tamaño de la lista
size_t size(Nodo *head) {
    size_t count = 0;
    while (head) {
        count++;
        head = head->sig;
    }
    return count;
}

// Limpiar toda la lista
void clear(Nodo **head) {
    while (*head) pop_front(head);
}

// Imprimir lista
void print_list(Nodo *head) {
    while (head) {
        printf("%d ", head->x);
        head = head->sig;
    }
    printf("\n");
}

int main() {
    Nodo *lista = NULL;
    char cmd[10];
    int val;

    printf("Ingrese comandos (pf x, pb x, pop, fin):\n");
    while (1) {
        if (scanf("%s", cmd) != 1) break;

        if (strcmp(cmd, "pf") == 0) {
            if (scanf("%d", &val) != 1) break;
            push_front(&lista, val);
        } else if (strcmp(cmd, "pb") == 0) {
            if (scanf("%d", &val) != 1) break;
            push_back(&lista, val);
        } else if (strcmp(cmd, "pop") == 0) {
            pop_front(&lista);
        } else if (strcmp(cmd, "fin") == 0) {
            break;
        } else {
            printf("Comando inválido.\n");
        }
    }

    printf("Lista final: ");
    print_list(lista);

    clear(&lista);
    return 0;
}

// Ejercicio 7: Punteros a función (callbacks)
#include <stdio.h>
#include <stdlib.h>

int doble(int x) {
    return 2 * x;
}

int cuadrado(int x) {
    return x * x;
}

// Aplica la operación op a todos los elementos del arreglo
void aplicar(int *a, size_t n, int (*op)(int)) {
    for (size_t i = 0; i < n; i++) {
        a[i] = op(a[i]);
    }
}

int main() {
    size_t n;
    printf("Ingrese el tamaño del arreglo: ");
    scanf("%zu", &n);

    int *arr = malloc(n * sizeof(int));
    if (!arr) {
        printf("Error de memoria.\n");
        return 1;
    }

    printf("Ingrese %zu enteros separados por espacio:\n", n);
    for (size_t i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int opcion;
    printf("Seleccione operación a aplicar:\n");
    printf("1 -> Doble\n");
    printf("2 -> Cuadrado\n");
    printf("Opción: ");
    scanf("%d", &opcion);

    if (opcion == 1) {
        aplicar(arr, n, doble);
    } else if (opcion == 2) {
        aplicar(arr, n, cuadrado);
    } else {
        printf("Opción inválida.\n");
        free(arr);
        return 1;
    }

    printf("Arreglo resultante: ");
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}

// Ejercicio 8: Archivo + estructuras
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char prod[32];
    int unidades;
    double precio;
} Venta;

int main() {
    char nombreArchivo[100];
    printf("Ingrese el nombre del archivo CSV: ");
    scanf("%s", nombreArchivo);

    FILE *fp = fopen(nombreArchivo, "r");
    if (!fp) {
        printf("No se pudo abrir el archivo.\n");
        return 1;
    }

    Venta *ventas = NULL;
    size_t n = 0, capacidad = 2;
    ventas = malloc(capacidad * sizeof(Venta));
    if (!ventas) {
        printf("Error de memoria.\n");
        fclose(fp);
        return 1;
    }

    while (!feof(fp)) {
        char linea[100];
        if (!fgets(linea, sizeof(linea), fp)) break;
        char *token = strtok(linea, ",");
        if (!token) continue;
        strncpy(ventas[n].prod, token, 31);
        ventas[n].prod[31] = '\0';

        token = strtok(NULL, ",");
        if (!token) continue;
        ventas[n].unidades = atoi(token);

        token = strtok(NULL, ",\n");
        if (!token) continue;
        ventas[n].precio = atof(token);

        n++;
        if (n >= capacidad) {
            capacidad *= 2;
            Venta *tmp = realloc(ventas, capacidad * sizeof(Venta));
            if (!tmp) {
                printf("Error de memoria.\n");
                free(ventas);
                fclose(fp);
                return 1;
            }
            ventas = tmp;
        }
    }

    fclose(fp);

    double totalVendido = 0;
    double ticketProm = 0;
    int maxUnidades = 0;
    char prodMasVendido[32] = "";

    for (size_t i = 0; i < n; i++) {
        double ventaTotal = ventas[i].unidades * ventas[i].precio;
        totalVendido += ventaTotal;
        ticketProm += ventaTotal;
        if (ventas[i].unidades > maxUnidades) {
            maxUnidades = ventas[i].unidades;
            strncpy(prodMasVendido, ventas[i].prod, 31);
            prodMasVendido[31] = '\0';
        }
    }

    if (n > 0) ticketProm /= n;

    printf("Total vendido: %.2f\n", totalVendido);
    printf("Producto más vendido: %s (%d unidades)\n", prodMasVendido, maxUnidades);
    printf("Ticket promedio: %.2f\n", ticketProm);

    free(ventas);
    return 0;
}

