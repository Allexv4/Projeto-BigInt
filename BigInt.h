// criar class bigint e suas funcionalidades e fazer as funcionalidades no bigint.cpp

#ifndef _bigint_H_
#define _bigint_H_
#include <limits>
#include <cstdint>
#include <cstddef>
#include <string>

class BigInt{
    private:
        bool neg;
        int nDig;
        int8_t* d;
        void correct();
        void increment();
        void decrement();
    public:
        BigInt(); // construtor default
        ~BigInt(); // destrutor
        BigInt(const BigInt& copi); // construtor por copia
        BigInt& operator=(const BigInt& copi); //atribui��o por copia
        BigInt (BigInt&& move); // construtor por movimento
        BigInt& operator = (BigInt&& move); //atribui��o por cmovimento
        BigInt(long long int N); // construtor apartir de numeros inteiros
        explicit BigInt (const std::string& S); // construtor apartir de uma string S
        bool isNeg() const { return neg; } // verifica se o numero � negativo ou nao
        int size() const { return nDig; }
        int operator[](int i) const;
        long long int toInt() const;
        friend std::ostream& operator<<(std::ostream& os, const BigInt& bi);
        friend std::istream& operator>>(std::istream& is, BigInt& bi);
        BigInt& operator++();    // incremento Pre-fixado
        BigInt operator++(int);  // incremento Pos-fixado
        BigInt& operator--();    // decremento pre-fixado
        BigInt operator--(int);  // decremento Pos-fixado
        bool isZero() const; // ve se um numero � ou nao 0
        // compara��es, opera��es, sobrecargas ...
        friend BigInt abs(const BigInt& X); //voltar um valor absoluto
        BigInt operator<<(int N) const;
        BigInt operator>>(int N) const;
        bool operator==(const BigInt& B) const;
        bool operator!=(const BigInt& B) const;
        bool operator<(const BigInt& B) const;
        bool operator<=(const BigInt& B) const;
        bool operator>(const BigInt& B) const;
        bool operator>=(const BigInt& B) const;
        BigInt operator+(const BigInt& B) const;
        BigInt operator-() const;
        BigInt operator-(const BigInt& B) const;
        BigInt operator*(const BigInt& B) const;
        void division(const BigInt& D, BigInt& Q, BigInt& R) const;
        BigInt operator/(const BigInt& D) const;
        BigInt operator%(const BigInt& D) const;
        BigInt operator!() const;
};
#endif



