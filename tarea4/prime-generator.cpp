/*
 * El problema nos dice que encontremos los números primos en el rango [m, n].
 * Dado que n puede ser tan grande como 1000000000, una criba tradicional fallaría por 
 * exceso de memoria. Sin embargo, como la diferencia (n - m) no supera 100000, 
 * podemos emplear una criba segmentada:
 * 
 * Entonces, vamos a precomputar los numeros primos hasta la raiz cuadrada de n
 * Creamos un arreglo booleano de tamaño (n - m + 1) para cubrir unicamente el 
 * intervalo [m, n]. Usamos los primos base para marcar los multiplos compuestos
 * dentro de nuestro segmento [m, n] e imprimimos los numeros restantes que 
 * resulten ser primos, cuidando el caso especial cuando m = 1, ya que el 1 no es primo
 * 
 * El algoritmo comienza leyendo el numero de casos de prueba 't'. Se contruye
 * una lista inicial de numeros primos pequeños hasta 31622 mediante una criba simple.
 * Para cada caso de prueba (m, n) sucede lo siguiente:
 * - Se define un vector booleano de tamaño (n - m + 1) inicializado en verdadero.
 * - Se ajusta el indice inicial para cada primo base de modo que comience a tachar
 * a partir del primer multiplo mayor o igual a m (asegurandose de no tachar 
 * el primo mismo).
 * - Si m == 1, se marcar explicitamente el numero 1 como no primo.
 * - Se Recorre el segmento e imprime los números que sigan marcados como primos.
 */

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Funcion para generar todos los primos pequeños hasta la raiz cuadrada de n
vector<int> simpleSieve(int limit) {
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int p = 2; p * p <= limit; ++p) {
        if (is_prime[p]) {
            for (int i = p * p; i <= limit; i += p) {
                is_prime[i] = false;
            }
        }
    }
    vector<int> primes;
    for (int p = 2; p <= limit; ++p) {
        if (is_prime[p]) {
            primes.push_back(p);
        }
    }
    return primes;
}

void solveSegmentedSieve() {
    int t;
    if (!(cin >> t)) return;

    // Limite maximo para la raiz cuadrada de 1000000000 es 31,622
    int max_sqrt = 31622;
    vector<int> base_primes = simpleSieve(max_sqrt);

    bool first_case = true;

    while (t--) {
        long long m, n;
        cin >> m >> n;

        // Si el primer caso ya paso, imprimimos la línea en blanco separadora
        if (!first_case) {
            cout << "\n";
        }
        first_case = false;

        // Arreglo booleano para el segmento [m, n]
        // El indice i corresponde al número (m + i)
        vector<bool> is_prime_segment(n - m + 1, true);

        // Marcar los multiplos de cada primo base dentro del rango [m, n]
        for (int p : base_primes) {
            if ((long long)p * p > n) break; 

            // Encontrar el primer multiplo de p que sea mayor o igual a m
            long long start = (m / p) * p;
            if (start < m) {
                start += p;
            }
            if (start < p * p) {
                start = (long long)p * p; // Empezar al menos desde p^2 para evitar tachar el primo mismo
            }

            // Marcar los multiplos de p en el segmento como no primos
            for (long long j = start; j <= n; j += p) {
                is_prime_segment[j - m] = false;
            }
        }

        // Imprimir los numeros primos encontrados en el segmento
        for (long long i = 0; i <= n - m; ++i) {
            long long current_num = m + i;
            if (current_num == 1) {
                is_prime_segment[i] = false; 
            }
            if (is_prime_segment[i]) {
                cout << current_num << "\n";
            }
        }
    }
}

int main() {
    cin.tie(NULL);

    solveSegmentedSieve();

    return 0;
}
