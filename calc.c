#include <stdio.h>

#define MAX 50
#define VALID(x) ((((x) <= '9') && ((x) >= '0')) || ((x) == ','))

// Funciones de operación
double suma(double x, double y)        { return x + y; }
double resta(double x, double y)       { return x - y; }
double division(double x, double y)    { return x / y; }
double multiplicacion(double x, double y) { return x * y; }
double potenciacion(double x, double y) {
    double result = 1;
    for (int i = 0; i < (int)y; i++) {
        result *= x;
    }
    return result;
}


// Manejo de inputs
double input(char *inputn) {
    double num = 0.0;
    int i = 0;
    int decimal = 0;
    double factor = 1.0;

    while (inputn[i] != '\0') {
        if (inputn[i] == ',') {
            decimal = 1;
            i++;
            continue;
        }

        if (inputn[i] < '0' || inputn[i] > '9') {
            printf("ERROR - Lo ingresado no es un número.\n");
            return 0;
        }

        if (!decimal) {
            num = num * 10 + (inputn[i] - '0');
        } else {
            factor /= 10.0;
            num += (inputn[i] - '0') * factor;
        }

        i++;
    }

    return num;
}



// Variables globales
char operandos[MAX];
double (*acciones[MAX])(double, double);

// Agregar nueva operación
void add_operation(char op, double (*operacion)(double, double)) {
    static int indice = 0;
    if (op == 0) {
        printf("El carácter ingresado para agregar no es válido.\n");
    } else {
        operandos[indice] = op;
        acciones[indice] = operacion;
        indice++;
    }
}

// Buscar y ejecutar operación
double calc_res(double x, double y, char op) {
    int indice = -1;
    double result = 0;
    for (int i = 0; i < MAX; i++) {
        if (operandos[i] == op) {
            indice = i;
            break;
        }
    }
    if (indice != -1) {
        result = acciones[indice](x, y);
    } else {
        printf("Operador '%c' no encontrado.\n", op);
    }
    return result;
}

// Main
int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Uso: ./calc <num1> <operador> <num2>\n");
        return 1;
    }

    // Registrar operaciones válidas
    add_operation('+', suma);
    add_operation('-', resta);
    add_operation('/', division);
    add_operation('x', multiplicacion);
    add_operation('^', potenciacion);

    double a = input(argv[1]);
    double b = input(argv[3]);
    char op = argv[2][0];

    double result = calc_res(a, b, op);
    if ((int)result == result) {
    printf("El resultado es: %d\n", (int)result);
    } else {
    printf("El resultado es: %.2f\n", result);
    }


    return 0;
}









/*
#include <stdio.h>

#define MAX 50
#define VALID(x) ( ( ( ( x ) <= ‘9’) && ( (x) >= ‘0’ || ( (x) == ‘,’))

// funciones de operacion
double suma (double x, double y);
double resta(double x, double y);
double division (double x, double y);
double multiplicacion(double x, double y);
double potenciacion (double x, double y);
double factorial (double x);

//funcion para agregar operacion y pintros a sus funciones
void add_operation(char o, double (*a) (double, double));

//funciones para reacionar al operando correspondiente
double calc_res(double x, double y, char op);

//funcion manejo de inputs
double input(char *input);

//lista de agregados
char operandos[MAX];
double (* acciones [MAX])(double, double);

int main(int argc, char * argv[])
{
	double result;
	add_operation('+', suma);
	add_operation('-', resta);
	add_operation('/', divisor
}

*/




