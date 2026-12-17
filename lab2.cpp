#include <iostream>
#include <stdexcept>
#include <cstddef>

using namespace std;

class Vector{

    public:
    //Пустой владеющий вектор
    Vector()
    : data_(), size_(0), owns_(true){}
    // Владеющий вектор заданного размера с нулями
    Vector(int size)
    {
        if (size >= 0)
        {
            size_ = size;
            data_ = new double[size_]();
            owns_ = true;
        }
        else
        {
            throw invalid_argument("size < 0");
             
        }
    }
    // Владеющий вектор с заданными значениями
    Vector(int size, double value)
    {
        if (size > 0)
        {
            size_ = size;
            data_ = new double[size_];
            for(int i = 0; i < size_; i++)
            {
                data_[i] = value;
            }
            owns_ = true;
        }
        else
        {
            throw invalid_argument("size < 0");
        }
    }
    // Невладеющий вектор над внешним массивом
    Vector(double* values, int size)
    {
        if (size >= 0 /*&& size <= sizeof(values)/sizeof(values[0])*/)
        {
            data_ = values;
            size_ = size;
            owns_ = false;
        }
        else
        {
            throw invalid_argument("invalid size");
        }
    }
    // КОПИРОВАНИЕ С СОХРАНЕНИЕМ ВЛАДЕНИЯ
    Vector(const Vector& other)
    {
        size_ = other.size_;
        owns_ = other.owns_;
        if(owns_)
        {
            data_ = new double[size_];
            for(int i=0;i<size_;i++)
            {
                data_[i] = other.data_[i];
            }
        }
        else
        {
            data_ = other.data_;
        }
    }

    ~Vector()
    {
        if(owns_)
        {
            delete[] data_;
        }
    }

    int Size() const
    {
        return size_;
    }

    bool OwnsMemory() const
    {
        return owns_;
    }


    void SetElement(int index, double value)
    {
        if(index >=0 && index < size_)
        {
            data_[index] = value;
        }
        else
        {
            throw invalid_argument("invalid index");
        }
    }

    double GetElement(int index) const
    {
        if(index >= 0 && index < size_)
        {
            return data_[index];
        }
        else
        {
            throw invalid_argument("out of range");
        }
    }

    double Dot(const Vector& other) const
    {
        if(other.size_ == size_)
        {
            double sum = 0.0;
            for(int i=0;i<size_;i++)
            {
                sum += data_[i]*other.data_[i];
            }
            return sum;
        }
        else
        {
            throw invalid_argument("size1 != size2");
        }
    }

    void Link(double* external_ptr, int size)
    {
        if(size < 0)
        {
            throw invalid_argument("wrong size");
            return;
        }
        if(owns_)
        {
            delete[] data_;
        }
        data_ = external_ptr;
        size_ = size;
        owns_ = false;
    
    }

    void Unlink()
    {
        if(owns_) return;

        double* owned_data;
        owned_data = new double[size_];
        for(int i = 0; i < size_; i++)
        {
            owned_data[i] = data_[i];
        }
        data_ = owned_data;
        owns_ = true;
    }


    private:
        double* data_;
        int size_;
        bool owns_;
};



int main()
{
    setlocale(LC_ALL, "Russian");

    // проверка конструктора по умолчанию
    Vector a;
    cout << "empty vector size: " << a.Size() << endl;
    cout << "empty vector owns: " << a.OwnsMemory() << endl;

    //проверка конструктора с заданными размерами
    cout << "если создаем вектор с отрицательным размером" << endl;
    try
    {
        Vector b(-10);
    }
    catch( exception& e)
    {
        cout << e.what() << '\n';
    }

    cout << "если пытаемся получить элемент за пределами массива" << endl;
    try
    {   
        Vector b(10);
        cout << b.GetElement(1000);
    }
    catch(const std::exception& e)
    {
        cout << e.what() << '\n';
    }

    cout << "если пытаемся задать элемент за пределами массива" << endl;
    try
    {
        Vector b(10);
        b.SetElement(1000, 1.0);
    }
    catch(const std::exception& e)
    {
        cout << e.what() << '\n';
    }
    cout << "вектор с заданным размером" << endl;
    Vector b(10);
    cout << "должно вывести 10 нулей" << endl;
    for(int i=0;i<10;i++)
        printf("%1f ", b.GetElement(i));
    cout << endl;
    cout << "Size: " << b.Size() << endl;
    cout << "OwnsMemory: " << b.OwnsMemory() << "\n\n";
    
    //проверка конструктора с размером и значениями
    cout << "Проверка для вектора с заданными значениями" << endl;
    try
    {
        Vector c(-10, 1.0);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }
    Vector c(10, 2.0);
    cout << endl << "size: " << c.Size() << endl;
    for(int i=0;i<10;i++)
        printf("%1f ", c.GetElement(i));
    cout << endl << "теперь поменяем 2 элемент на что-то другое" << endl;
    c.SetElement(2, -1.0);
    for(int i=0;i<10;i++)
        printf("%1f ", c.GetElement(i));
    cout << endl << "скалярное произведение" << endl;
    cout << "bc = " << b.Dot(c) << endl;
    cout << "cb = " << c.Dot(b) << endl;
    cout << "Скалярное произведение разных по размеру векторов: " << endl;
    try
    {
        Vector other(5, -1.0);
        cout << c.Dot(other);
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }

    cout << endl << "невладеющий режим" << endl;
    double ext_array[6] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  
    Vector d(ext_array, 6);
    for(int i = 0; i<6; i++)
        printf("%f ", d.GetElement(i));
    cout << endl << "size: "<< d.Size() << endl;
    cout << "owns: "<< d.OwnsMemory() << endl;

    cout << "теперь сделаем владеющим" << endl;
    d.Unlink();
    for(int i = 0; i<6; i++)
        printf("%f ", d.GetElement(i));
    cout << endl << "owns: " << d.OwnsMemory() << endl;

    cout << endl << "если указать размер меньше" << endl;
    Vector d_small(ext_array, 4);
    for(int i = 0; i<4; i++)
        printf("%f ", d_small.GetElement(i));


    cout << endl << "привяжем внешний массив к пустому вектору" << endl;
    
    a.Link(ext_array, 6);
    for(int i = 0; i<6; i++)
        cout << a.GetElement(i) << " ";
    cout << endl;
    cout << "owns: " <<  a.OwnsMemory() << endl;
    cout << "size: " << a.Size() << endl;

    cout << "копирование" << endl;
    Vector one_more_a(a);
    for(int i = 0; i < 6; i++)
        cout << one_more_a.GetElement(i) << " ";
    cout << endl << "owns: " << endl;

    
    
    

    return 0;
}