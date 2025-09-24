#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

// -------------------- List1D --------------------
template <typename T>
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D();

    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    string toString() const;
    void removeAt(int index);
    
    template <typename U>
    friend ostream &operator<<(ostream &os, const List1D<U> &list);
};

// -------------------- List2D --------------------
template <typename T>
class List2D
{
private:
    IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D();

    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;
    void insertRow(const List1D<T> &row);
    void removeRow(int rowIndex);

    template <typename U> 
    friend ostream &operator<<(ostream &os, const List2D<U> &matrix);
};

struct InventoryAttribute
{
    string name;
    double value;
    InventoryAttribute() : name(""), value(0.0) {}
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
    bool operator==(const InventoryAttribute &other) const {
        return (this->name == other.name) && (this->value == other.value);
    }
    friend ostream &operator<<(ostream &os, const InventoryAttribute &attr)
    {
        os << fixed << setprecision(6) << attr.name << ": " << attr.value;
        return os;
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;

public:
    InventoryManager();
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);
    InventoryManager(const InventoryManager &other);

    int size() const;
    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix(int index) const;
    List1D<string> getProductNames(int index) const;
    List1D<int> getQuantities(int index) const;
    string toString() const;
};

// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D()
{
    // TODO
    pList = new XArrayList<T>();
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++){
        pList->add(T());
    }
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++){
        pList->add(array[i]);
    }
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < other.size(); i++) {
        pList->add(other.get(i)); 
    }
}

template <typename T>
List1D<T>::~List1D()
{
    // TODO
//    if(pList){
//       delete pList;
//    }
}

template <typename T>
int List1D<T>::size() const
{
    // TODO
    return pList->size();
}

template <typename T>
T List1D<T>::get(int index) const
{
    // TODO
    return pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    // TODO
    pList->removeAt(index);
    pList->add(index, value);
}

template <typename T>
void List1D<T>::add(const T &value)
{
    // TODO
    pList->add(value);
}

template <typename T>
void List1D<T>::removeAt(int index)
{
//    if (index < 0 || index >= pList->size()) {
//        throw std::out_of_range("Index out of range");
//    }
    pList->removeAt(index);
}

template <typename T>
string List1D<T>::toString() const
{
    // TODO
    return pList->toString();
}

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list)
{
    // TODO
    os << list.toString();
    return os;
}

// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D()
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows)
{
    // TODO
    if (!array || num_rows <= 0) {
        throw std::invalid_argument("Invalid array pointer or num_rows <= 0");
    }
    pMatrix = new XArrayList<IList<T>*>(); 

    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < array[i].size(); j++) {
        }

        try {
            List1D<T>* list1DPtr = new List1D<T>(array[i]);
            if (!list1DPtr) {
                throw std::runtime_error("Memory allocation for list1DPtr failed");
            }

            IList<T>* rowPtr = reinterpret_cast<IList<T>*>(list1DPtr);
            pMatrix->add(rowPtr);
        } catch (const std::exception& e) {
            throw;
        }
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < other.rows(); i++) {
        List1D<T> rowCopy = other.getRow(i);
        IList<T> *newRow = new XArrayList<T>();
        for (int j = 0; j < rowCopy.size(); j++) {
            newRow->add(rowCopy.get(j));
        }
        pMatrix->add(newRow);
    }
}

template <typename T>
List2D<T>::~List2D()
{
    // TODO
//    for (int i = 0; i < pMatrix->size(); i++) {
//        IList<T>* rowPtr = pMatrix->get(i);
//        if (!rowPtr) {
//            continue;
//        }
//        if (reinterpret_cast<uintptr_t>(rowPtr) < 0x1000) {
//            continue;
//        }
//        List1D<T>* list1DPtr = reinterpret_cast<List1D<T>*>(rowPtr);
//        if (list1DPtr) {
//            delete list1DPtr;
//        } else {
//            cout << "Error: list1DPtr is NULL for row " << i << endl;
//        }
//    }
//    delete pMatrix;
}

template <typename T>
int List2D<T>::rows() const
{
    // TODO
    return pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row)
{
    // TODO
//    if (rowIndex < 0 || rowIndex >= pMatrix->size()) {
//        throw std::out_of_range("Row index out of range");
//    }
//    delete pMatrix->get(rowIndex);
//    pMatrix->add(rowIndex, (IList<T>*) new List1D<T>(row));
//    if (rowIndex < 0 || rowIndex >= pMatrix->size()) {
//        throw std::out_of_range("Row index out of range");
//    }

    // L?y hàng cu và xóa n?u t?n t?i
    
    
//    IList<T>* oldRow = pMatrix->get(rowIndex);
//    if (oldRow) {
//        delete oldRow;
//    }
//
//    pMatrix->removeAt(rowIndex);
//
//    IList<T>* newRow = reinterpret_cast<IList<T>*>(new List1D<T>(row));
//    pMatrix->add(newRow);

    delete pMatrix->get(rowIndex);
    pMatrix->add(rowIndex, (IList<T>*) new List1D<T>(row));
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    // TODO
//    if (rowIndex < 0 || rowIndex >= pMatrix->size()) {
//        throw std::out_of_range("Row index out of range");
//    }
    IList<T>* rowPtr = pMatrix->get(rowIndex);
    List1D<T>* list1DPtr = reinterpret_cast<List1D<T>*>(rowPtr);
    if (!list1DPtr) {
        throw std::runtime_error("Error: Failed to cast IList<T>* to List1D<T>* in get()");
    }
    if (colIndex < 0 || colIndex >= list1DPtr->size()) {
        throw std::out_of_range("Column index out of range");
    }
    return list1DPtr->get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const
{
    // TODO
//    if (rowIndex < 0 || rowIndex >= pMatrix->size()) {
//        throw std::out_of_range("Row index out of range");
//    }
    IList<T>* rowPtr = pMatrix->get(rowIndex);
    List1D<T>* list1DPtr = reinterpret_cast<List1D<T>*>(rowPtr);
    if (!list1DPtr) {
        throw std::runtime_error("Error: getRow() failed to cast IList<T>* to List1D<T>*");
    }
    return *list1DPtr;
}

template <typename T>
string List2D<T>::toString() const
{
    // TODO
    stringstream ss;
    ss << "[";
    for (int i = 0; i < pMatrix->size(); i++) {
        if (i > 0) ss << ", ";
        IList<T>* rowPtr = pMatrix->get(i);
        List1D<T>* list1DPtr = reinterpret_cast<List1D<T>*>(rowPtr);
        if (!list1DPtr) {
            ss << "Error: Invalid row";
        } else {
            ss << list1DPtr->toString();
        }
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix)
{
    // TODO
    os << matrix.toString();
    return os;
}

template <typename T>
void List2D<T>::insertRow(const List1D<T> &row) {
    IList<T>* newRow = reinterpret_cast<IList<T>*>(new List1D<T>(row));

    pMatrix->add(newRow);
}

template <typename T>
void List2D<T>::removeRow(int rowIndex) {
    if (rowIndex < 0 || rowIndex >= pMatrix->size()) {
        throw std::out_of_range("Row index out of range");
    }

    IList<T>* oldRow = pMatrix->get(rowIndex);
    if (oldRow) {
        delete oldRow;
    }

    pMatrix->removeAt(rowIndex);
}

// -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager()
{
    // TODO
    attributesMatrix = List2D<InventoryAttribute>();
    productNames = List1D<string>();
    quantities = List1D<int>();
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities)
{
    // TODO
    attributesMatrix = matrix;
    productNames = names;
    this->quantities = quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    attributesMatrix = other.attributesMatrix;
    productNames = other.productNames;
    quantities = other.quantities;
}

int InventoryManager::size() const
{
    // TODO
    return productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
    return attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const
{
    // TODO
    if (index < 0 || index > productNames.size()) throw std::out_of_range("Index is invalid!");
    return productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    if (index < 0 || index > productNames.size()) throw std::out_of_range("Index is invalid!");
    return quantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity)
{
    // TODO
    //if (index < 0 || index >= size()) throw out_of_range("Index out of range");
    for (int i = index; i < size() - 1; i++){
        productNames.set(i, productNames.get(i + 1));
        quantities.set(i, quantities.get(i + 1));
    }
    quantities.set(size() - 1, 0);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
    //cout << "Debug: attributesMatrix.rows() = " << attributesMatrix.rows() << endl;

    attributesMatrix.setRow(attributesMatrix.rows(), attributes);
    productNames.add(name);
    quantities.add(quantity);
}

void InventoryManager::removeProduct(int index)
{
    // TODO
    //if (index < 0 || index >= productNames.size()) throw std::out_of_range("Index is invalid!");
    //if (index < 0 || index >= size()) throw std::out_of_range("Index is invalid!");

    attributesMatrix.removeRow(index); 
    productNames.removeAt(index); 
    quantities.removeAt(index);    
}

List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                       const double &maxValue, int minQuantity, bool ascending) const
{
    // TODO 
    List1D<string> result;
    for (int i = 0; i < productNames.size(); i++) {
        List1D<InventoryAttribute> attributes = attributesMatrix.getRow(i);
        int quantity = quantities.get(i);
        bool matched = false;
        for (int j = 0; j < attributes.size(); j++) {
            InventoryAttribute attr = attributes.get(j);
            if (attr.name == attributeName && attr.value >= minValue && attr.value <= maxValue) {
                matched = true;
                break;
            }
        }
        if (matched && quantity >= minQuantity) {
            result.add(productNames.get(i));
        }
    }
    if (ascending) {
        for (int i = 0; i < result.size() - 1; i++) {
            for (int j = i + 1; j < result.size(); j++) {
                if (result.get(i) > result.get(j)) {
                    string temp = result.get(i);
                    result.set(i, result.get(j));
                    result.set(j, temp);
                }
            }
        }
    }
    return result;
}

void InventoryManager::removeDuplicates()
{
    // TODO
    for (int i = size() - 1; i > 0; i--) { 
        for (int j = i - 1; j >= 0; j--) { 
            if (productNames.get(i) == productNames.get(j)) {
                int newQuantity = quantities.get(j) + quantities.get(i);
                quantities.set(j, newQuantity);
                removeProduct(i);
                break;  
            }
        }
    }
}

InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                         const InventoryManager &inv2)
{
    // TODO
    InventoryManager result(inv1);
    for (int i = 0; i < inv2.size(); i++) {
        result.addProduct(inv2.getProductAttributes(i), inv2.getProductName(i), inv2.getProductQuantity(i));
    }
    return result;
}

void InventoryManager::split(InventoryManager &section1,
                             InventoryManager &section2,
                             double ratio) const
{
    // TODO
    int splitIndex = size() * ratio;
    for (int i = 0; i < splitIndex; i++) {
        section1.addProduct(getProductAttributes(i), getProductName(i), getProductQuantity(i));
    }
    for (int i = splitIndex; i < size(); i++) {
        section2.addProduct(getProductAttributes(i), getProductName(i), getProductQuantity(i));
    }
}

List2D<InventoryAttribute> InventoryManager::getAttributesMatrix(int index) const
{
    // TODO
//    if (index < 0 || index >= attributesMatrix.rows()) {
//        throw std::out_of_range("Index out of range");
//    }

    List2D<InventoryAttribute> result;
    result.setRow(0, attributesMatrix.getRow(index));  
    return result;
}

List1D<string> InventoryManager::getProductNames(int index) const
{
    // TODO
//    if (index < 0 || index >= productNames.size()) {
//        throw std::out_of_range("Index out of range");
//    }

    List1D<string> result;
    result.add(productNames.get(index));  
    return result;
}

List1D<int> InventoryManager::getQuantities(int index) const
{
    // TODO
//    if (index < 0 || index >= quantities.size()) {
//        throw std::out_of_range("Index out of range");
//    }

    List1D<int> result;
    result.add(quantities.get(index));  
    return result;
}

string InventoryManager::toString() const
{
    // TODO
     stringstream ss;
    ss << "InventoryManager[\n";
    ss << "  AttributesMatrix: " << attributesMatrix.toString() << ",\n";
    ss << "  ProductNames: " << productNames.toString() << ",\n";
    ss << "  Quantities: " << quantities.toString() << "\n";
    ss << "]";
    return ss.str();
}

#endif /* INVENTORY_MANAGER_H */
