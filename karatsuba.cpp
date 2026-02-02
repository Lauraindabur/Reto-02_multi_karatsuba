#include <vector>
#include <iostream>
using namespace std;

int numDigitosMayor(const vector<int>& x, const vector<int>& y) {
    return max(x.size(), y.size());
}

vector<int> suma(const vector<int>& x, const vector<int>& y) {
    vector<int> res;
    int carry = 0;
    int i = x.size() - 1;
    int j = y.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int xi = (i >= 0) ? x[i] : 0;
        int yj = (j >= 0) ? y[j] : 0;
        int s = xi + yj + carry;
        res.insert(res.begin(), s % 10);
        carry = s / 10;
        i--; j--;
    }
    return res;
}

vector<int> resta(const vector<int>& x, const vector<int>& y) {
    vector<int> res;
    int borrow = 0;
    int i = x.size() - 1;
    int j = y.size() - 1;

    while (i >= 0) {
        int xi = x[i];
        int yj = (j >= 0) ? y[j] : 0;
        int diff = xi - yj - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else borrow = 0;
        res.insert(res.begin(), diff);
        i--; j--;
    }

    while (res.size() > 1 && res[0] == 0)
        res.erase(res.begin());

    return res;
}
//lo necesitamos porquecuando multiplicamos por potencias de 10 agregamos ceros

vector<int> agregar(const vector<int>& v, int k) {
    vector<int> r = v;
    while (k--) r.push_back(0);
    return r;
}

vector<int> karatsuba(vector<int> x, vector<int> y) {

   //primero crear el caso base cuando uno solo o los dos   tiene una cifra
    if (x.size() == 1 || y.size() == 1) {
        vector<int> res;
        int carry = 0;

        if (x.size() > y.size()) swap(x, y);

        for (int i = y.size() - 1; i >= 0; i--) {
            int prod = x[0] * y[i] + carry;
            res.insert(res.begin(), prod % 10);
            carry = prod / 10;
        }
        if (carry) res.insert(res.begin(), carry);
        return res;
    }
//se inicia el caso recursivo 
    int n = numDigitosMayor(x, y);
    while (x.size() < n) x.insert(x.begin(), 0);
    while (y.size() < n) y.insert(y.begin(), 0);

    int m = n / 2; //de aca sacamos la cantidad de digtios en las que queda partido el numero
    int k = n - m;  //esta es para sber el tamañode la baja

    vector<int> a(x.begin(), x.begin() + k);   //parte alta del 1er numero
    vector<int> b(x.begin() + k, x.end());
    vector<int> c(y.begin(), y.begin() + k);   //parte alta del 2do numero
    vector<int> d(y.begin() + k, y.end());

    vector<int> ac = karatsuba(a, c);
    vector<int> bd = karatsuba(b, d);
    vector<int> ab = suma(a, b);
    vector<int> cd = suma(c, d);
    vector<int> abcd = karatsuba(ab, cd);

    vector<int> ad_por_bc = resta(resta(abcd, ac), bd);

    vector<int> ac_shift = agregar(ac, 2 * m);
    vector<int> adbc_shift = agregar(ad_por_bc, m);

    return suma(suma(ac_shift, adbc_shift), bd);
}

int main() {
    int numero1, numero2;
    vector<int> numeroUno, numeroDos;

    cout << "Ingrese el primer numero: ";
    cin >> numero1;
    cout << "Ingrese el segundo numero: ";
    cin >> numero2;

    if (numero1 == 0) numeroUno.push_back(0);
    if (numero2 == 0) numeroDos.push_back(0);

    while (numero1 > 0) {
        numeroUno.insert(numeroUno.begin(), numero1 % 10);
        numero1 /= 10;
    }

    while (numero2 > 0) {
        numeroDos.insert(numeroDos.begin(), numero2 % 10);
        numero2 /= 10;
    }

    vector<int> resultado = karatsuba(numeroUno, numeroDos);

    cout << "Resultado: ";  //para no tender a daños en la lógica se rellena el vector resutlado con ceros a la izquierda si es necesario
    for (int d : resultado) cout << d;
    cout << endl;

    return 0;
}
