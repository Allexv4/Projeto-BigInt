#include "BigInt.h"
#include <iostream>
#include <cctype>
#include <cmath>
BigInt::BigInt() : neg(false), nDig(1), d(new int8_t[1]{0}){}
/*construtor default inicializando com um valor 0
 onde neg recebe false numero de digitos � um e d �
 um ponteiro que aponta para int8_t com valor 0 */
BigInt::~BigInt(){
    delete [] d; // libera a memoria
}
BigInt::BigInt(const BigInt& copi) : neg(copi.neg), nDig(copi.nDig), d(new int8_t[copi.nDig]){
    for (int i = 0;i<nDig; i++){ // construtor por copia
        d[i] = copi.d[i];
    }
}
BigInt& BigInt::operator=(const BigInt& copi){ // atribu��o por copia "roubo"
    if (this != &copi) {
        delete[] d;
        neg = copi.neg;
        nDig = copi.nDig;
        d = new int8_t[nDig];
        for (int i=0; i<nDig; i++){
            d[i] = copi.d[i];
        }
    }
    return *this;
}
BigInt::BigInt(BigInt && movi): neg(movi.neg), nDig(movi.nDig), d(movi.d) { // construtor por movimento
    movi.d = nullptr; // aponto para nada
    movi.nDig = 0; //nao tem mais digitos
    movi.neg = false;
}
BigInt& BigInt::operator=(BigInt&& movi){
    delete[] d;
    neg = movi.neg;
    nDig = movi.nDig;
    d = movi.d;
    movi.d = nullptr;
    movi.nDig = 0;
    movi.neg = false;
    return *this;
}
BigInt::BigInt(long long int N) {
    if (N==0){ // fazendo ser zero q nem o construtor default
        neg = false;
        nDig = 1;
        d = new int8_t[1];
        d[0] = 0;
        return;
    }
    neg = N<0;
    long long vab = std::llabs(N);
    nDig = 1 + trunc(log10(fabs(N)));
    d = new int8_t[nDig];
    for(int i =0; i<nDig; i++){
        d[i] = fabs(vab%10);
        vab /= 10;
    }
}
BigInt::BigInt(const std::string& S){ // construtor criando um bigint apartir de uma string
    if (S.empty()){
        std::cerr << "erro";
        //faz ser 0 que nem o default
        neg = false;
        nDig = 1;
        d = new int8_t[1];
        d[0] = 0;
        return;
    }
    neg = false;
    size_t ini = 0;
    if(S[0] == '+' || S[0] == '-') {
        if (S.size() == 1){
            std::cerr << "erro";
            //fazendo ser zero
            neg = false;
            nDig = 1;
            d = new int8_t[1];
            d[0] = 0;
        }
        ini = 1;
        neg = (S[0] == '-');
    }
    nDig = S.size() - ini;
    d = new int8_t[nDig];

    for (int i = 0; i < nDig; ++i) {
        char C = S[S.size() - 1 - i];
        if (!std::isdigit(C)) {
            std::cerr << "erro";
            delete[] d;
            neg = false;
            nDig = 1;
            d = new int8_t[1];
            d[0] = 0;
            return;
        }
        d[i] = static_cast<int8_t>(C - '0');
    }
    correct();

}
void BigInt::correct() { // corrijindo caso bigint seja um valor fora das especifica��es
    if (nDig <= 0 || d == nullptr) {
        //fazendo ser 0 novamente
        neg = false;
        nDig = 1;
        d = new int8_t[1]{0};
        return;
    }

    int newNDig = nDig;
    while (newNDig > 1 && d[newNDig - 1] == 0) { //elimina digitos a esquerda ex:0075
        newNDig--;
    }

    if (newNDig != nDig) {
        int8_t* newD = new int8_t[newNDig];
        for (int i = 0; i < newNDig; i++) {
            newD[i] = d[i];
        }
        delete[] d;
        d = newD;
        nDig = newNDig;
    }

    if (nDig == 1 && d[0] == 0) {
        neg = false;
    }
}
int BigInt::operator[](int i) const {
    if (i < 0 || i >= nDig) {
        return 0;
    }
    return d[i];
}
long long int BigInt::toInt() const { // acessa numa posi��o i de uma forma segura
    if (nDig > 19) {
        std::cerr << "erro numero de digitos maior que o esperado";
        return 0;
    }

    long long resultado = 0;
    for (int i = nDig - 1; i >= 0; --i) {
        resultado = resultado * 10 + d[i];
        if (resultado < 0) {
            std::cerr << "Erro ";
            return 0;
        }
    }
    return neg ? -resultado : resultado;
}
std::ostream& operator<<(std::ostream& os, const BigInt& bi) { // impress�o
    if (bi.neg) os << '-';
    for (int i = bi.nDig - 1; i >= 0; --i) {
        os << static_cast<int>(bi.d[i]);
    }
    return os;
}
std::istream& operator>>(std::istream& is, BigInt& bi) { // leitura dos numeros
    // Libera memoria
    delete[] bi.d;
    bi.d = nullptr;
    bi.nDig = 0;
    bi.neg = false;
    is >> std::ws;
    char c = is.peek();
    // Verifica o sinal
    if (c == '+' || c == '-') {
        bi.neg = (c == '-');
        is.get();
        c = is.peek();
    }

    //lendo apenas digitos validos
    bool digitolido = false;
    while (isdigit(c)) {
        digitolido = true;
        int8_t digito = static_cast<int8_t>(c - '0');
        is.get();

        // realoca o array
        int8_t* newD = new int8_t[bi.nDig + 1];
        for (int i = 0; i < bi.nDig; ++i) {
            newD[i + 1] = bi.d[i]; // desloca todos os digitos para a direita
        }
        newD[0] = digito;

        delete[] bi.d;
        bi.d = newD;
        bi.nDig++;

        c = is.peek();
    }
    if (!digitolido){
        bi.d = new int8_t[1]{0};
        bi.nDig = 1;
        bi.neg = false;
    }

    // remove os zeros que estao a esquerda)
    bi.correct();
    return is;
}
void BigInt::increment() { // incremento +1
    int k = 0;
    d[k]++;

    while (k < nDig - 1 && d[k] > 9) {
        d[k] = 0;
        k++;
        d[k]++;
    }

    if (k == nDig - 1 && d[k] > 9) {
        int8_t* newD = new int8_t[nDig + 1];
        for (int i = 0; i < nDig; i++) {
            newD[i] = d[i];
        }
        newD[nDig - 1] = 0;
        newD[nDig] = 1;
        delete[] d;
        d = newD;
        nDig++;
    }
}
void BigInt::decrement() { // decremento -1
    int k = 0;
    d[k]--;

    while (k < nDig - 1 && d[k] < 0) {
        d[k] = 9;
        k++;
        d[k]--;
    }

    if (k == nDig - 1 && d[k] <= 0) {
        if (nDig > 1) {
            int8_t* newD = new int8_t[nDig - 1];
            for (int i = 0; i < nDig - 1; i++) {
                newD[i] = d[i];
            }
            delete[] d;
            d = newD;
            nDig--;
        } else {
            if (neg) {
                d[0] = 0;
                neg = false;
            } else {
                d[0] = 1;
                neg = true;
            }
        }
    }
}
BigInt& BigInt::operator++() { //pre-fixado
    if (!neg) {
        increment();
    } else {
        decrement();
    }
    return *this;
}

BigInt BigInt::operator++(int) { //pos
    BigInt temp = *this;
    ++(*this);
    return temp;
}

BigInt& BigInt::operator--() { // pre
    if (neg) {
        increment();
    } else {
        decrement();
    }
    return *this;
}

BigInt BigInt::operator--(int) { //pos
    BigInt temp = *this;
    --(*this);
    return temp;
}
bool BigInt::isZero() const { // verifica se um numero � ou nao � zero
    return nDig == 1 && d[0] == 0;
}
BigInt abs(const BigInt& X) { // faz voltar um valor absoluto de um numero
    BigInt result = X;
    result.neg = false;
    return result;
}
BigInt BigInt::operator<<(int N) const {
    if (N <= 0 || isZero())
        return *this;

    BigInt C;
    delete[] C.d;
    C.neg = neg;
    C.nDig = nDig + N;
    C.d = new int8_t[C.nDig];

    for (int i = 0; i < C.nDig; ++i) {
        C.d[i] = (i < N ? 0 : d[i - N]);
    }

    return C;
}
BigInt BigInt::operator>>(int N) const {
    if (N <= 0 || isZero())
        return *this;

    if (N >= nDig)
        return BigInt(0);

    BigInt C;
    delete[] C.d;
    C.neg = neg;
    C.nDig = nDig - N;
    C.d = new int8_t[C.nDig];

    for (int i = 0; i < C.nDig; ++i)
        C.d[i] = d[i + N];

    return C;
}
// operadores de compara��o como ==, !=, menor que, maior que etc
bool BigInt::operator==(const BigInt& B) const {
    if (neg != B.neg || nDig != B.nDig)
        return false;

    for (int i = 0; i < nDig; ++i)
        if (d[i] != B.d[i])
            return false;

    return true;
}
bool BigInt::operator!=(const BigInt& B) const {
    return !(*this == B);
}
bool BigInt::operator<(const BigInt& B) const {
    if (neg && !B.neg) return true;
    if (!neg && B.neg) return false;

    if (neg && B.neg) return abs(B) < abs(*this);

    if (nDig < B.nDig) return true;
    if (nDig > B.nDig) return false;

    for (int i = nDig - 1; i >= 0; --i) {
        if (d[i] < B.d[i]) return true;
        if (d[i] > B.d[i]) return false;
    }

    return false;
}
bool BigInt::operator<=(const BigInt& B) const {
    return *this < B || *this == B;
}

bool BigInt::operator>(const BigInt& B) const {
    return B < *this;
}

bool BigInt::operator>=(const BigInt& B) const {
    return !(*this < B);
}
BigInt BigInt::operator+(const BigInt& B) const {
    BigInt C;
    if (!neg && !B.neg) {
        C.nDig = 1 + std::max(nDig, B.nDig);
        delete[] C.d;
        C.d = new int8_t[C.nDig];
        int carry = 0;
        for (int i = 0; i < C.nDig; i++) {
            C.d[i] = (*this)[i] + B[i] + carry;
            if (C.d[i] > 9) {
                C.d[i] = C.d[i] - 10;
                carry = 1;
            } else {
                carry = 0;
            }
        }
        C.correct();
    } else if (neg && B.neg) {
        C = -(abs(*this) + abs(B));
    } else if (!neg && B.neg) {
        if (abs(*this) >= abs(B)) {
            C.nDig = nDig;
            delete[] C.d;
            C.d = new int8_t[C.nDig];
            int carry = 0;
            for (int i = 0; i < C.nDig; i++) {
                C.d[i] = (*this)[i] - B[i] - carry;
                if (C.d[i] < 0) {
                    C.d[i] = C.d[i] + 10;
                    carry = 1;
                } else {
                    carry = 0;
                }
            }
            C.correct();
        } else {
            C = -(abs(B) - abs(*this));
        }
    } else {
        if (abs(*this) >= abs(B)) {
            C = -(abs(*this) - abs(B));
        } else {
            C = B - abs(*this);
        }
    }
    return C;
}
BigInt BigInt::operator-() const { // operator- unario que retorna o negativo de um bigint
    if (isZero()) {
        return *this;
    }
    BigInt result = *this;
    result.neg = !neg;
    return result;
}
BigInt BigInt::operator-(const BigInt& B) const {
    return *this + (-B);
}
BigInt BigInt::operator*(const BigInt& B) const {
    if (isZero() || B.isZero()){
        return 0;
    }
    BigInt C;
    C.neg = (neg != B.neg);
    C.nDig = (nDig + B.nDig);
    delete[] C.d;
    C.d = new int8_t[C.nDig];
    for (int k = 0; k < C.nDig; k++){
        C.d[k] = 0;
    }
    for (int i = 0; i < nDig; i++){
        for (int j = 0; j < B.nDig; j++){
            int k = i+j;
            C.d[k] = C.d[k] + d[i] * B.d[j];
            while (C.d[k] > 9){
                int carry = C.d[k] / 10;
                C.d[k] = C.d[k] % 10;
                k++;
                C.d[k] = C.d[k] + carry;
            }
        }
    }
    C.correct();
    return C;
}
void BigInt::division(const BigInt& D, BigInt& Q, BigInt& R) const{
    if (isZero() || D.isZero()){
        if (D.isZero()){
            std::cerr << "indeterminado" ;
        }
        Q = BigInt(0);
        R = BigInt(0);
        return;
    }
    if (abs(*this) < abs(D)){
        Q = 0;
        R = *this;
        return;
    }
    Q = BigInt(0);
    R = BigInt(0);
    int nComp = D.nDig;
    R = abs(*this) >> (nDig-nComp);
    if (R < abs(D)){
        nComp ++;
        R = abs(*this) >> (nDig-nComp);
    }
    int div = 0;
    while (R >= abs(D)){
        R = R - abs(D);
        div++;
    }
    Q = BigInt(0);
    Q.d[0] = div;
    while (nComp < nDig){
        nComp ++;
        R = R<<1; 
        if ((nDig - nComp) >= 0) {
            R.d[0] = d[nDig-nComp];
        } else {
            R.d[0] = 0;
        }
        div = 0;
        while (R >= abs(D)){
            R = R - abs(D);
            div ++;
        }
        Q = Q << 1;
        Q.d[0] = div;
    }
    Q.neg = (neg != D.neg);
    if (!(R.isZero())){
        R.neg = neg;
    }
    Q.correct();
    R.correct();
}
//operator/ e % binarios
BigInt BigInt::operator/(const BigInt& D) const {
    BigInt Q, R;
    division(D, Q, R);
    return Q;
}

BigInt BigInt::operator%(const BigInt& D) const {
    BigInt Q, R;
    division(D, Q, R);
    return R;
}
BigInt BigInt::operator!() const{
    if (neg){
        std::cerr << "nao existe fatorial de numero negativo";
        return BigInt(0);
    }
    if(isZero() || *this == BigInt(1)){
        return 1;
    }
    return *this * !(*this - BigInt(1));
}
