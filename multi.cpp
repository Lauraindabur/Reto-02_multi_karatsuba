#include <iostream>
#include <vector>
using namespace std;

//multiplicacion binarios

// Usuario ingesa los numeros binarios,  se ingresan  en arreglos luego multiplicar el arreglo, 
// y el resultado darlo en uno nuevo ya con el resultado de la multiplicacion

// 2 en binario -> 10 

int main(){

int numeroa;
int numerob;
vector<int> a;
vector<int> b;
vector<int> resultado;

cout << "Ingresa el primer numero: ";
cin >> numeroa;
cout  << "Ingresa el segundo numero: ";
cin >> numerob;


    while (numeroa > 0){
        a.insert(a.begin(), numeroa % 10);  // se pone al inicio del vector el ultimo digito a eso se refiere el %10
        numeroa= numeroa /10; //quitamos esta cifra que ya se ingresó, del numeroa
    }

    while (numerob > 0){
        b.insert(b.begin(), numerob % 10);   //quitamos una cifra al numero y lo agregamos al vector al inicio 
        numerob= numerob /10; //quitamos esta cifra del input
    }   
    resultado.assign(a.size() + b.size(),0);    //que todos los espacios se llenen con 0 y crea un espacio de más por si hay carry final 
    
    //-----multiplicacion
    for (int i=b.size()-1; i>=0; i--){
       if  (b[i] == 1){
            int carry =0;
            int indicer= resultado.size() - (b.size() - i);

            for(int j= a.size()-1; j>=0; j--){
                resultado[indicer] += a[j] + carry ;

                if(resultado[indicer] >= 2){
                    carry=1;
                    resultado[indicer] -= 2; //asi solo queda con 0 ó 1
                }else {
                    carry=0;
                }
                indicer --;
            }

            while (carry>0){
                resultado[indicer] += carry;
                if (resultado[indicer] >= 2){
                    carry = 1;
                    resultado[indicer] -= 2;
                } else{
                    carry = 0;
                }

                indicer --;
            }
        } 
            
    }


    bool primer1 = false;
    cout << "Resultado: ";
    for(int posicion : resultado){
        if(posicion == 1) primer1 = true;
        if(primer1) cout << posicion; //cumple si primeruno=true
    }
    if(!primer1) cout << 0; // si el resultado es 0
    cout << endl;

}






