/*
 * Debemos  encontrar dos números enteros X e Y tales que cumplan la ecuación 
 * A * X + B * Y = D, donde D es el maximo comun divisor (MCD) de A y B. 
 * Adems, la suma de sus valores absolutos (|X| + |Y|) debe ser la más 
 * pequeña posible y, si hay empate, que X sea menor o igual que Y.
 * 
 * Como una ecuacion de este tipo tiene infinitas soluciones que se mueven en 
 * cadena, podemos generar todas las opciones posibles usando un parametro de 
 * ajuste llamado k. 
 * 
 * Para encontrar el punto donde la suma de los valores absolutos es minima 
 * vamos a ver donde la grafica de las soluciones cruza o se acerca al cero. 
 * Por eso, calculamos los candidatos de k ideales tomando en cuenta los
 * puntos donde X se acerca a 0 y donde Y se acerca a 0. Luego, evaluamos 
 * un rango alrededor de ellos para seleccionar la mejor combinacion.
 * 
 * Entonces, comenzamos aplicando la función recursiva del algoritmo extendido 
 * de euclides para obtener el MCD de A y B, junto con una solucion inicial 
 * base (x0, y0).Luego, se calculan los saltos o incrementos que permiten
 * movernos entre las distintas soluciones validas de X e Y usando el parametro
 * k. Se identificar los valores aproximados de k donde X e Y se acercan a cero,
 * y se genera un conjunto de candidatos de k. Luego, se recorren los candidato 
 * de k para calcular sus respectivos valores de X e Y, midiendo la suma de sus
 * valores absolutos (|X| + |Y|).
 *
 * De aqui, se compararan las sumas para conservar la menor de ellas, 
 * aplicando la regla de desempate y se imprimen los valores optimos de X, Y
 * y el MCD obtenido para cada línea de entrada.
 */

#include <iostream>
#include <set>
#include <cstdlib>

using namespace std;

typedef long long ll;

// funcion que calcula el MCD y encuentra los coeficientes base x e y
ll extended_gcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { 
        x = 1; 
        y = 0; 
        return a; 
    }
    ll x1, y1;
    ll d = extended_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return d;
}

void solve() {
    ll A, B;
    while (cin >> A >> B) {
        ll x0, y0;
        ll d = extended_gcd(A, B, x0, y0);

        ll step_x = B / d;
        ll step_y = A / d;

        // almacenar los candidatos de k sin repetir valores
        set<ll> cands;
        
        // Buscamos los puntos clave donde X esta cerca de 0 y donde Y esta 
        // cerca de 0
        ll k1 = -x0 / step_x;   // k aproximado para que X ≈ 0
        ll k2 =  y0 / step_y;   // k aproximado para que Y ≈ 0
        
        // Evaluamos un rango alrededor de esos puntos clave
        for (ll t = -3; t <= 3; ++t) {
            cands.insert(k1 + t);
            cands.insert(k2 + t);
        }

        bool first = true;
        ll best_x = 0, best_y = 0, min_sum = 0;

        // Probamos cada candidato de k para encontrar el que minimice la norma
        for (ll k : cands) {
            ll cx = x0 + k * step_x;
            ll cy = y0 - k * step_y;
            ll s  = llabs(cx) + llabs(cy);

            if (first) {
                first = false;
                best_x = cx; 
                best_y = cy; 
                min_sum = s;
            } else {
                bool better = false;
                if (s < min_sum) {
                    better = true;
                } else if (s == min_sum) {
                    // si la suma empata, preferimos que X sea menor o igual que Y
                    if ((cx <= cy) && !(best_x <= best_y)) {
                        better = true;
                    }
                }
                
                if (better) { 
                    best_x = cx; 
                    best_y = cy; 
                    min_sum = s; 
                }
            }
        }

        // Imprimir el resultado 
        cout << best_x << " " << best_y << " " << d << "\n";
    }
}

int main() {
    cin.tie(NULL);
    
    solve();
    
    return 0;
}
