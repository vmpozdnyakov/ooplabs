#include <iostream>
#include <string>
#include <stdio.h>
#include <cmath>

using namespace std;

// class Human{
//     int age;
//     string name;

//     void SayName(){
//         cout << name << endl;
//     }
// };

class ComplexNumber{
    public:
    float GetReal() const{
        return re;
    }

    float GetImag() const {
        return im;
    }

    float GetModulus() const {
        return modul;
    }

    float GetArgument() const {
        return argument;
    }

    void SetAlgebraic(float a, float b){
        re = a;
        im = b;
        modul = sqrt(a*a + b*b);
        if (b>=0)
            argument = acos(a/modul);
        else
            argument = 2*M_PI - acos(a/modul);

        return;
    }

    void SetPolar(float r, float phi){
        modul = r;
        argument = phi;
        re = r*cos(phi);
        im = r*sin(phi);

        if (im>=0)
            argument = acos(re/modul);
        else
            argument = 2*M_PI - acos(re/modul);
    


        return;
    }

    void SetReal(float a){
        re = a;
        float b = im;
        modul = sqrt(a*a + b*b);
        if (b>=0)
            argument = acos(a/modul);
        else
            argument = 2*M_PI - acos(a/modul);
        return;
    }

    void SetImag(float b){
        im = b;
        float a = re;
        modul = sqrt(a*a + b*b);
        if (b>=0)
            argument = acos(a/modul);
        else
            argument = 2*M_PI - acos(a/modul);

        return;
    }

    private:

    float re = 0.0;
    float im = 0.0;
    float modul = 0.0;
    float argument = 0.0;

};

int main(){

    float a, b;
    ComplexNumber z;
    const ComplexNumber y;

    cout << y.GetReal() << " " << y.GetImag() << " " << y.GetModulus() << " " << y.GetArgument() << endl;


    cout << "задайте число в алгебраической форме" << endl;
    cin >> a >> b;
    z.SetAlgebraic(a, b);
    cout << "re = " << z.GetReal() << endl;
    cout << "im = " << z.GetImag() << endl;
    cout << "|z| = " << z.GetModulus() << endl;
    cout << "arg = " << z.GetArgument() << endl;
    cout << endl;

    cout << "задайте следующее число в полярной форме" << endl;
    cin >> a >> b;
    ComplexNumber p;
    p.SetPolar(a,b);
    cout << "re = " << p.GetReal() << endl;
    cout << "im = " << p.GetImag() << endl;
    cout << "|z| = " << p.GetModulus() << endl;
    cout << "arg = " << p.GetArgument() << endl;
    cout << endl;

    cout << "измените действительную часть числа" << endl;
    cin >> a;
    p.SetReal(a);
    cout << "re = " << p.GetReal() << endl;
    cout << "im = " << p.GetImag() << endl;
    cout << "|z| = " << p.GetModulus() << endl;
    cout << "arg = " << p.GetArgument() << endl;

    cout << "измените мнимую часть числа" << endl;
    cin >> b;
    p.SetImag(b);
    cout << "re = " << p.GetReal() << endl;
    cout << "im = " << p.GetImag() << endl;
    cout << "|z| = " << p.GetModulus() << endl;
    cout << "arg = " << p.GetArgument() << endl;

    cout << endl;
    cout << "зачтите мне лабу" << endl;

    return 0;
    


}