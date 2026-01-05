//
// Created by aldin on 18/03/2025.
//
// .h govori zapravo sta moja lista moze raditi a sva logika je u .tpp
#ifndef XORLINKEDLIST_H
#define XORLINKEDLIST_H
#include "Node.h" // includamo Node jer ce nam trebati
#include <initializer_list> // omogucava da se napravi ovakva lista XorLinkedList<int> l = {1,2,3,4};

template<typename Data>
class XorLinkedList {
private:
    // privatni su jer su unutarnje stanje liste i ne smiju se mjenjati izvana
    Node<Data>* head{}; // pointer pokazuje na prvi node u listi, incijaliziramo ga na nullptr, treba da znamo odakle krece lista
    int size{0};// broj elemenata u listi, krece sa 0
public:
    // constructors
    XorLinkedList() = default; // pravim praznu listu
    XorLinkedList(std::initializer_list<Data> list); // omogucava da napises XORLinkedList<tip> l = {}
    // da sam imao samo default constructor tj obicnu listu morao bih rucno dodavati elemente

    // copy semantics
    // src druga lista od koje kopiram podatke
    // isti po vrijednostima razliciti u memoriji
    XorLinkedList(const XorLinkedList<Data>& src);
    XorLinkedList<Data>& operator=(const XorLinkedList<Data>& src);
    // ovo koristimo kako bi kopirali NODOVE, ali sa istim vrijednostima

    // move semantics - ne kopiras nodove vec ih samo preuzimas
    XorLinkedList(XorLinkedList<Data>&& src) noexcept; // && je objekat koji je privremen i uskoro ce nestati
    XorLinkedList<Data>& operator=(XorLinkedList<Data>&& src) noexcept; // ovo se koristi kad prepisujem postojeci objekat
    // noexcept znaci da ova funkcija nece baciti exception


    // copy se koristi kada zelis 2 nezavisne liste
    // move se koristi kada zelim da prebacim prvijednosti sa jede liste na drugu

    // destructor
    ~XorLinkedList(); // čišćenje memorije, koristi se kada funkcija izadje iz scopea, brise funkcije

    void add_to_front(const Data& data); // const smo stavili ovdje da naglasimo da se ne kopira
    void add_to_back(const Data& data);
    void remove_from_front();
    void remove_from_back();
    Data& get(int index);
    int count() const;
    void reverse();
    // iterator
    class Iterator;
    Iterator begin();
    Iterator end();
    // overloading []
    const Data& operator[](int index) const;
    Data& operator[](int index);

    // Already implemented; do not modify.
    Node<Data>* get_head() const;
    friend Node<Data>* ptr_xor(Node<Data>* p, Node<Data>* q);
};

#include "XorLinkedList.tpp"

#endif //XORLINKEDLIST_H
