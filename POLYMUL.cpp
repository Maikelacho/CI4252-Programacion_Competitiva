#include <iostream>
#include <vector>
#include <complex>
#include <cmath>

using namespace std;

/* En el ejercicio se pide multiplicar dos polinomios de grado n rapido. Entonces, en vez de multiplicar
 * termino por termino lo cual seria un poco más lento, usamos FFT tal que pasamos los polinomios a puntos, 
 * multiplicamos uno a uno, regresamos a coeficientes y redondeamos al entero mas cercano.
 * 
 * Para este caso se uso la recursiva ya que se entiende mucho mas facil al leerla porque sigue directo la 
 * idea de dividir en pares e impares, es mas corta de escribir sin enredos de indices y para
 * los limites de este ejercicio funciona sobrada de tiempo.
 *
 * Por lo tanto, simplemente aplique el algoritmo FFT estandar ya conocido, adaptandolo para que sea claro 
 * y conciso.
 */

using Complejo = complex<double>;
const double PI = acos(-1.0);

// FFT recursiva 
void fft(vector<Complejo>& a, bool invertir) { // invertir = false para la normal y true para inversa
    int n = a.size();
    if (n == 1) return;

    // Primeramente separamos los coeficientes en posiciones pares e impares
    vector<Complejo> pares(n / 2), impares(n / 2);
    for (int i = 0; i < n / 2; i++) {
        pares[i] = a[2 * i];
        impares[i] = a[2 * i + 1];
    }

    // Hacemos llamada recursivamente para cada mitad
    fft(pares, invertir);
    fft(impares, invertir);

    // Finalmente combinamos los resultados usando las raicess de la unidad
    double angulo = 2.0 * PI / n * (invertir ? -1.0 : 1.0);
    Complejo w(1.0, 0.0);
    Complejo paso(cos(angulo), sin(angulo));

    for (int i = 0; i < n / 2; i++) {
        Complejo par = pares[i];
        Complejo impar = w * impares[i];

        a[i] = par + impar;
        a[i + n / 2] = par - impar;

        w *= paso;
    }
}

vector<long long> multiplicarPolinomios(const vector<long long>& A, const vector<long long>& B) {
    int tamFinal = A.size() + B.size() - 1;

    // Se busca la menor potencia de 2 mayor o igual a tamFinal
    int n = 1;
    while (n < tamFinal) {
        n *= 2;
    }

    // Luego, se pasan los coeficientes a números complejos y se rellenan con ceros hasta n
    vector<Complejo> fa(A.begin(), A.end());
    vector<Complejo> fb(B.begin(), B.end());
    fa.resize(n, 0);
    fb.resize(n, 0);

    // Ahora se evaluan ambos polinomios
    fft(fa, false);
    fft(fb, false);

    for (int i = 0; i < n; i++) {
        fa[i] *= fb[i];
    }

    fft(fa, true);

    // recuperamos los coeficientes enteros redondeando y dividiendo entre n
    vector<long long> resultado(tamFinal);
    for (int i = 0; i < tamFinal; i++) {
        resultado[i] = round(fa[i].real() / n);
    }

    return resultado;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int casos;
    cin >> casos;

    while (casos--) {
        int grado;
        cin >> grado;

        vector<long long> polA(grado + 1), polB(grado + 1);
        for (int i = 0; i <= grado; i++) cin >> polA[i];
        for (int i = 0; i <= grado; i++) cin >> polB[i];

        vector<long long> producto = multiplicarPolinomios(polA, polB);

        for (int i = 0; i < producto.size(); i++) {
            if (i > 0) cout << ' ';
            cout << producto[i];
        }
        cout << '\n';
    }

    return 0;
}