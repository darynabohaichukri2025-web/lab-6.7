#include <iostream>
using namespace std;

// Інтерфейс предиката
template<class T>
class Predicate
{
public:
    virtual bool operator()(T x) = 0;
};

// Додатні числа
template<class T>
class Positive : public Predicate<T>
{
public:
    virtual bool operator()(T x)
    {
        return x > 0;
    }
};

// Від’ємні числа
template<class T>
class Negative : public Predicate<T>
{
public:
    virtual bool operator()(T x)
    {
        return x < 0;
    }
};

// Парні числа
template<class T>
class Even : public Predicate<T>
{
public:
    virtual bool operator()(T x)
    {
        return x % 2 == 0;
    }
};

// Непарні числа
template<class T>
class Odd : public Predicate<T>
{
public:
    virtual bool operator()(T x)
    {
        return x % 2 != 0;
    }
};

// Нульові елементи
template<class T>
class Zero : public Predicate<T>
{
public:
    virtual bool operator()(T x)
    {
        T zero = T();
        return x == zero;
    }
};

// Копіювання всіх елементів
template<class T>
void copy(T* begin, T* end, T* to)
{
    for (T* from = begin; from < end; from++)
    {
        *to = *from;
        to++;
    }
}

// Копіювання елементів за умовою
template<class T>
int copy_if(T* begin, T* end, T* to, Predicate<T>& p)
{
    int n = 0;

    for (T* from = begin; from < end; from++)
    {
        if (p(*from))
        {
            *to = *from;
            to++;
            n++;
        }
    }

    return n;
}

int main()
{
    int a[5] = { 1, -2, 0, 4, -5 };

    int b[5];
    int c[5];
    int d[5];
    int e[5];
    int f[5];
    int g[5];

    // copy()
    copy(&a[0], &a[5], &b[0]);

    cout << "Copy all elements:" << endl;

    for (int i = 0; i < 5; i++)
        cout << b[i] << ' ';

    cout << endl << endl;

    // Додатні
    Predicate<int>* pos = new Positive<int>();

    int n = copy_if(&a[0], &a[5], &c[0], *pos);

    cout << "Copy positive elements:" << endl;

    for (int i = 0; i < n; i++)
        cout << c[i] << ' ';

    cout << endl << endl;

    // Від’ємні
    Predicate<int>* neg = new Negative<int>();

    int k = copy_if(&a[0], &a[5], &d[0], *neg);

    cout << "Copy negative elements:" << endl;

    for (int i = 0; i < k; i++)
        cout << d[i] << ' ';

    cout << endl << endl;

    // Парні
    Predicate<int>* even = new Even<int>();

    int m = copy_if(&a[0], &a[5], &e[0], *even);

    cout << "Copy even elements:" << endl;

    for (int i = 0; i < m; i++)
        cout << e[i] << ' ';

    cout << endl << endl;

    // Непарні
    Predicate<int>* odd = new Odd<int>();

    int p = copy_if(&a[0], &a[5], &f[0], *odd);

    cout << "Copy odd elements:" << endl;

    for (int i = 0; i < p; i++)
        cout << f[i] << ' ';

    cout << endl << endl;

    // Нульові
    Predicate<int>* zero = new Zero<int>();

    int q = copy_if(&a[0], &a[5], &g[0], *zero);

    cout << "Copy zero elements:" << endl;

    for (int i = 0; i < q; i++)
        cout << g[i] << ' ';

    cout << endl;

    delete pos;
    delete neg;
    delete even;
    delete odd;
    delete zero;

    return 0;
}