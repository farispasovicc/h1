//
// Created by aldin on 18/03/2025.
//

#ifndef XORLINKEDLIST_TPP
#define XORLINKEDLIST_TPP

#include <cstdint>   // uintptr_t za XOR nad adresama
#include <iterator>  // std::iterator za iterator bazu

/**
 * These methods are already implemented for you.
 */

// Funkcija spaja dvije adrese XOR-om i vraća rezultat kao pokazivač na Node.
template<typename Data>
Node<Data>* ptr_xor(Node<Data> *p, Node<Data> *q) {
    return reinterpret_cast<Node<Data>*>(reinterpret_cast<uintptr_t>(p) ^ reinterpret_cast<uintptr_t>(q)); // XOR adresa p i q
}

// Funkcija vraća head pokazivač (korisno za testove).
template<typename Data>
Node<Data> *XorLinkedList<Data>::get_head() const {
    return head; // vrati prvi node
}

/**
 * Your implementations below this comment.
 */

// Destruktor oslobađa svu memoriju (briše sve node-ove) da ne bude memory leak.
template<typename Data>
XorLinkedList<Data>::~XorLinkedList() {
    Node<Data>* prev = nullptr;                     // prethodni node (na početku nema)
    Node<Data>* curr = head;                        // trenutni node kreće od head-a
    while (curr != nullptr) {                       // prolazi dok ne dođe do kraja
        Node<Data> *next = ptr_xor(prev, curr->both); // iz prev i curr->both računamo sljedeći node
        delete prev;                                // brišemo prethodni node (sigurno jer imamo next)
        prev = curr;                                // pomjeri prev na curr
        curr = next;                                // pomjeri curr na next
    }
    delete prev;                                    // brišemo zadnji preostali node
    head = nullptr;                                 // lista je sada prazna
    size = 0;                                       // reset veličine
}

// Copy konstruktor pravi duboku kopiju liste (nove node-ove, iste vrijednosti).
template<typename Data>
XorLinkedList<Data>::XorLinkedList(const XorLinkedList<Data> &src) {
    head = nullptr;                                 // nova lista počinje prazna
    size = 0;                                       // veličina 0
    Node<Data>* prev = nullptr;                     // prethodni node u src
    Node<Data> *curr = src.head;                    // trenutni node u src kreće od src.head
    while (curr != nullptr) {                       // prolazi kroz src listu
        add_to_back(curr->data);                    // kopira vrijednost u novu listu (novi node)
        Node<Data>* next = ptr_xor(prev, curr->both); // računa sljedeći node u src
        prev = curr;                                // pomjeri prev
        curr = next;                                // pomjeri curr
    }
}

// Copy assignment prvo očisti trenutnu listu pa uradi duboku kopiju iz src.
template<typename Data>
XorLinkedList<Data> &XorLinkedList<Data>::operator=(const XorLinkedList<Data> &src) {
    if (this == &src) return *this;                 // zaštita od a = a
    this->~XorLinkedList();                         // obriši postojeće node-ove ove liste
    head = nullptr;                                 // reset head
    size = 0;                                       // reset size
    Node<Data>* prev = nullptr;                     // prethodni u src
    Node<Data> *curr = src.head;                    // trenutni u src
    while (curr != nullptr) {                       // prolazi kroz src
        add_to_back(curr->data);                    // kopira vrijednost u novu node strukturu
        Node<Data>* next = ptr_xor(prev, curr->both); // računa sljedeći u src
        prev = curr;                                // pomjeri prev
        curr = next;                                // pomjeri curr
    }
    return *this;                                   // vrati referencu na objekat
}

// Move konstruktor preuzima pokazivače iz src (bez kopiranja) i isprazni src.
template<typename Data>
XorLinkedList<Data>::XorLinkedList(XorLinkedList<Data> &&src) noexcept {
    head = src.head;                                // preuzmi head pokazivač
    size = src.size;                                // preuzmi veličinu
    src.head = nullptr;                             // src postaje prazna lista
    src.size = 0;                                   // src size na 0
}

// Move assignment obriše svoju listu pa preuzme pokazivače iz src i isprazni src.
template<typename Data>
XorLinkedList<Data> &XorLinkedList<Data>::operator=(XorLinkedList<Data> &&src) noexcept {
    if (this ==  &src) return *this;                // zaštita od self-move
    this->~XorLinkedList();                         // obriši postojeće node-ove
    head = src.head;                                // preuzmi head
    size = src.size;                                // preuzmi size
    src.head = nullptr;                             // isprazni src
    src.size = 0;                                   // isprazni src size
    return *this;                                   // vrati referencu na objekat
}

// Konstruktor sa initializer_list omogućava XorLinkedList<int> l{1,2,3}.
template<typename Data>
XorLinkedList<Data>::XorLinkedList(std::initializer_list<Data> list) {
    head = nullptr;                                 // lista počinje prazna
    size = 0;                                       // size 0
    for (auto it = list.begin(); it != list.end(); it++) { // prolaz kroz sve elemente liste
        add_to_back(*it);                           // dodaj vrijednost na kraj
    }
}

// Dodaje novi node na početak liste i ažurira XOR vezu starog head-a.
template<typename Data>
void XorLinkedList<Data>::add_to_front(const Data &data) {
    Node<Data>* newNode = new Node<Data>();         // alociraj novi node
    newNode->data = data;                           // upiši vrijednost
    newNode->both = ptr_xor<Data>(nullptr, head);   // prev=null, next=stari head
    if (head != nullptr) {                          // ako lista nije prazna
        Node<Data>* next = ptr_xor<Data>(nullptr, head->both); // izračunaj stari next head-a
        head->both = ptr_xor<Data>(newNode,next);   // postavi head->both na newNode XOR next
    }
    head = newNode;                                 // novi node postaje head
    ++size;                                         // povećaj size
}

// Dodaje novi node na kraj liste; prolazi do zadnjeg node-a XOR traversalom.
template<typename Data>
void XorLinkedList<Data>::add_to_back(const Data &data) {
    Node<Data>* node = new Node<Data>();            // alociraj novi node
    node->data = data;                              // upiši vrijednost
    node->both = ptr_xor<Data>(nullptr, nullptr);   // trenutno nema prev ni next
    if (head == nullptr) {                          // ako je lista prazna
        head = node;                                // node postaje head
        ++size;                                     // povećaj size
        return;                                     // kraj
    }
    Node<Data>* prev = nullptr;                     // prev na početku nema
    Node<Data>* curr = head;                        // curr kreće od head-a
    Node<Data>* next = ptr_xor<Data>(prev, curr->both); // izračunaj sljedeći node
    while (next != nullptr) {                       // idi dok ne dođeš do zadnjeg
        prev = curr;                                // pomjeri prev
        curr = next;                                // pomjeri curr
        next = ptr_xor<Data>(prev, curr->both);     // izračunaj novi next
    }
    node->both = ptr_xor<Data>(curr, nullptr);      // novi node: prev=zadnji, next=null
    curr->both = ptr_xor<Data>(prev, node);         // zadnji node: next postaje novi node
    ++size;                                         // povećaj size
}

// Briše prvi node, postavlja novi head i popravi XOR vezu novog head-a.
template<typename Data>
void XorLinkedList<Data>::remove_from_front() {
    if (head == nullptr) {                          // ako je prazna lista
        throw std::out_of_range("List is empty");   // baci grešku
    }
    Node<Data>* old = head;                         // sačuvaj stari head
    Node<Data>* next = ptr_xor<Data>(nullptr, head->both); // izračunaj sljedeći (novi head)
    if (next != nullptr) {                          // ako ima više od 1 element
        Node<Data>* next_next = ptr_xor<Data>(old, next->both); // izračunaj node poslije next
        next->both = ptr_xor<Data>(nullptr, next_next); // novi head: prev=null, next=next_next
    }
    delete old;                                     // obriši stari head
    head=next;                                      // postavi novi head
    --size;                                         // smanji size
}

// Briše zadnji node; prolazi do kraja i popravi XOR vezu pretposljednjeg node-a.
template<typename Data>
void XorLinkedList<Data>::remove_from_back() {
    if (head == nullptr) {                          // ako je prazna lista
        throw std::out_of_range("List is empty");   // baci grešku
    }
    Node<Data>* prev = nullptr;                     // prev na početku nema
    Node<Data>* curr = head;                        // curr kreće od head-a
    Node<Data>* next = ptr_xor<Data>(prev, curr->both); // izračunaj sljedeći
    if (next == nullptr) {                          // ako postoji samo jedan node
        delete curr;                                // obriši ga
        head = nullptr;                             // lista postaje prazna
        --size;                                     // smanji size
        return;                                     // kraj
    }
    while (next != nullptr) {                       // prolaz do zadnjeg node-a
        Node<Data>* tmp = ptr_xor<Data>(curr, next->both); // izračunaj node poslije next
        prev = curr;                                // pomjeri prev
        curr = next;                                // pomjeri curr
        next = tmp;                                 // pomjeri next
    }
    Node<Data>* prevprev = ptr_xor<Data>(curr, prev->both); // izračunaj pretpretposljednji
    prev->both = ptr_xor<Data>(prevprev, nullptr);  // pretposljednji: next=null
    delete curr;                                    // obriši zadnji node
    --size;                                         // smanji size
}

// Vraća referencu na element na indeksu tako što prolazi XOR traversalom index koraka.
template<typename Data>
Data &XorLinkedList<Data>::get(int index) {
    if (index < 0 || index >= size) {               // provjera granica
        throw std::out_of_range("Index is out of range"); // baci grešku
    }
    Node<Data>* prev=nullptr;                       // prev na početku nema
    Node<Data>* curr=head;                          // curr kreće od head-a
    for (int i=0; i<index; ++i) {                   // pomjeri se index puta
        Node<Data>* next = ptr_xor<Data>(prev, curr->both); // izračunaj sljedeći node
        prev = curr;                                // pomjeri prev
        curr = next;                                // pomjeri curr
    }
    return curr->data;                              // vrati podatak iz pronađenog node-a
}

// Vraća broj elemenata u listi (O(1) jer čuvamo size).
template<typename Data>
int XorLinkedList<Data>::count() const {
    return size;                                    // vrati veličinu
}

// Reverse okrene listu tako što nađe zadnji node i postavi ga kao novi head.
template<typename Data>
void XorLinkedList<Data>::reverse() {
    if (head==nullptr) return;                      // prazna lista ostaje prazna
    Node<Data>* prev = nullptr;                     // prev na početku nema
    Node<Data>* curr = head;                        // curr kreće od head-a
    Node<Data>* next = ptr_xor<Data>(prev, curr->both); // izračunaj sljedeći
    while (next != nullptr) {                       // idi do kraja liste
        prev = curr;                                // pomjeri prev
        curr = next;                                // pomjeri curr
        next = ptr_xor<Data>(prev, curr->both);     // izračunaj novi next
    }
    head=curr;                                      // zadnji node postaje novi head
}

// Iterator omogućava prolazak kroz listu; čuva current i prev da računa next XOR-om.
template <typename Data>
class XorLinkedList<Data>::Iterator : public std::iterator<std::forward_iterator_tag, Data> {
private:
    Node<Data>* current;                            // trenutni node iteratora
    Node<Data>* prev;                               // prethodni node iteratora
public:
    explicit Iterator(Node<Data>* current) : current(current), prev(nullptr) {} // start iteratora

    Data& operator*() {                             // *it daje element
        return current->data;                       // vrati podatak trenutnog node-a
    }
    Iterator& operator++() {                        // ++it pomjera naprijed
        Node<Data>* next = ptr_xor<Data>(prev, current->both); // izračunaj sljedeći node
        prev = current;                             // pomjeri prev
        current = next;                             // pomjeri current
        return *this;                               // vrati ažurirani iterator
    }

    Iterator operator++(int) {                      // it++ vraća staro stanje
        Iterator tmp = *this;                       // kopija starog iteratora
        ++(*this);                                  // pomjeri iterator
        return tmp;                                 // vrati staru kopiju
    }

    bool operator==(const Iterator& other) const {  // poređenje iteratora
        return current == other.current;            // jednaki ako su na istom node-u
    }

    bool operator!=(const Iterator& other) const {  // nejednakost
        return current != other.current;            // različiti ako nisu na istom node-u
    }
};

// begin vraća iterator na prvi node (head).
template<typename Data>
typename XorLinkedList<Data>::Iterator XorLinkedList<Data>::begin() {
    return Iterator(head);                          // start iteracije
}

// end vraća iterator na nullptr (marker za kraj).
template<typename Data>
typename XorLinkedList<Data>::Iterator XorLinkedList<Data>::end() {
    return Iterator(nullptr);                       // kraj iteracije
}

// const operator[] omogućava čitanje iz const liste (bez mijenjanja vrijednosti).
template<typename Data>
const Data& XorLinkedList<Data>::operator[](int index) const {
    return const_cast<XorLinkedList<Data>*>(this)->get(index); // koristi get bez dupliranja koda
}

// non-const operator[] omogućava i mijenjanje elementa (list[i] = ...).
template<typename Data>
Data& XorLinkedList<Data>::operator[](const int index) {
    return get(index);                              // vrati referencu na element
}

#endif //XORLINKEDLIST_TPP
