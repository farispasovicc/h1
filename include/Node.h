//
// Created by aldin on 18/03/2025.
//

#ifndef NODE_H   // header guard sprječava višestruko uključivanje fajla
#define NODE_H

// Node predstavlja osnovnu jedinicu XOR linked liste i čuva podatak
// te jednu XOR vezu prema prethodnom i sljedećem node-u.
template<typename Data>
struct Node {
    Data data;  // vrijednost koju node čuva (npr. int, string, objekat)
    Node<Data>* both{}; // pokazivač koji sadrži XOR adresa prev i next node-a
    // both = prev XOR next
    // {} inicijalizira pokazivač na nullptr
    // * znači da se čuva adresa node-a, a ne sam node
};

#endif //NODE_H                            // kraj header guarda
