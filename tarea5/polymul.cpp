/*
 * Si multiplicamos termino a termino tarda O(n^2) por caso. Pero usando FFT pasamos los
 * polinomios a puntos, multiplicamos uno a uno en tiempo lineal y regresamos
 * a los coeficientes en O(M log M), donde M es la siguiente potencia de 2
 * que cubra al menos 2n + 1 terminos.
 *
 * El algoritmo va ejecutarse de la siguiente manera: 
 * Primero se lee la cantidad de casos, en cada uno, el tamaño y coeficientes de los polinomios.
 * Luego se busca `tam_fft`, la menor potencia de 2 >= 2 * tam + 1, se copian los polinomios
 * en arreglos complejos de tamaño `tam_fft` y se aplica FFT a cada uno; se multiplican elemento 
 * por elemento de los arreglos transformados. Ahora se aplica FFT inversa para volver al espacio
 * de coeficientes y se redondea la parte real de los primeros 2 * tam + 1 valores y se imprimen
 * separados por espacio.
 */

#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <algorithm>

using namespace std;

using cd = complex<long double>;
const long double PI = acosl(-1.0L);

// FFT iterativa: si `invertir` es true calcula la transformada inversa
void fft(vector<cd>& datos, bool invertir) {
    int tam = (int)datos.size();

    // Permutacion por inversion de bits para ordenar el arreglo in-place
    for (int i = 1, j = 0; i < tam; ++i) {
        int bit = tam >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            swap(datos[i], datos[j]);
        }
    }

    // Mariposas por bloques de tamaño 2, 4, 8, ..., tam
    for (int bloque = 2; bloque <= tam; bloque <<= 1) {
        long double angulo = 2.0L * PI / bloque * (invertir ? -1.0L : 1.0L);
        cd paso_w(cosl(angulo), sinl(angulo));

        for (int inicio = 0; inicio < tam; inicio += bloque) {
            cd w(1.0L, 0.0L);
            for (int k = 0; k < bloque / 2; ++k) {
                cd par = datos[inicio + k];
                cd impar = datos[inicio + k + bloque / 2] * w;
                datos[inicio + k] = par + impar;
                datos[inicio + k + bloque / 2] = par - impar;
                w *= paso_w;
            }
        }
    }

    if (invertir) {
        for (cd& val : datos) {
            val /= tam;
        }
    }
}

void resolver() {
    int tam;
    if (!(cin >> tam)) return;

    int total_coefs = 2 * tam + 1;
    int tam_fft = 1;
    while (tam_fft < total_coefs) {
        tam_fft <<= 1;
    }

    vector<cd> pol_a(tam_fft, 0), pol_b(tam_fft, 0);

    for (int i = 0; i <= tam; ++i) {
        long long coef;
        cin >> coef;
        pol_a[i] = cd((long double)coef, 0.0L);
    }

    for (int i = 0; i <= tam; ++i) {
        long long coef;
        cin >> coef;
        pol_b[i] = cd((long double)coef, 0.0L);
    }

    // Evaluamos polinomios
    fft(pol_a, false);
    fft(pol_b, false);

    // Multiplicacion punto a punto
    for (int i = 0; i < tam_fft; ++i) {
        pol_a[i] *= pol_b[i];
    }

    // Se recuperan coeficientes con FFT inversa
    fft(pol_a, true);

    for (int idx = 0; idx < total_coefs; ++idx) {
        if (idx > 0) cout << " ";
        cout << llround(pol_a[idx].real());
    }
    cout << "\n";
}

int main() {
    int casos;
    if (cin >> casos) {
        while (casos--) {
            resolver();
        }
    }

    return 0;
}