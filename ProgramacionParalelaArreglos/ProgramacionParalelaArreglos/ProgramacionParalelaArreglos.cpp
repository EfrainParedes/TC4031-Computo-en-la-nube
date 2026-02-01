// ProgramacionParalelaArreglos.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

// Incluir librerias 'iostream' y 'omp.h'
#include <iostream> 
#include <omp.h>

// Definir variables
#define N 1000                      //Elementos de los arreglos
#define chunk 100                   //Tamaño de los pedazos que cada hilo procesará 
#define mostrar 20                  //Número de datos a imprimir en la consola

void imprimeArreglo(float* d);      //Declarar función para imprimir el arreglo


int main()
{
    std::cout << "Sumando Arreglos en Paralelo!\n";
    float a[N], b[N], c[N];         //Declarar los arreglos
    int i;                          //Declarar variable iterativa para los ciclos for
    
    //Ciclo para llenar los arreglos de entrada con valores aleatorios
    for (i = 0; i < N; i++)
    {
        a[i] = i * 10;              //Valor "aleatorio" para matriz a
        b[i] = (i + 3) * 3.7;       //Valor "aleatorio" para matriz b
    }
    int pedazos = chunk;            //Declarar variable para el tamaño de bloques

    //Paraleliza el ciclo for en donde se comparten los valores de los arreglos pero cada hilo tiene su propio valor de i
    #pragma omp parallel for \
    shared(a,b,c,pedazos) private(i)\
    schedule(static, pedazos)
    
    //Ciclo para sumar los arreglos
    for (i = 0; i < N; i++)
        c[i] = a[i] + b[i];


    //Imprime los valores a 'mostrar' de los 3 arreglos (a,b,c)
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a);
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b);
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
    imprimeArreglo(c);
}

//Función para imprimir el arreglo
void imprimeArreglo(float *d)
{
    //Ciclo para imprimir los valores de los arreglos determinados por 'mostrar'
    for (int x = 0; x < mostrar; x++)
        std::cout << d[x] << " - ";
    std::cout << std::endl;
}