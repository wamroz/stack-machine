#include <iostream>
#include <cmath>
using namespace std;

#define MAX_STACK_DEPTH 1000

typedef struct element {
    char value;
    struct element* next;
} element;

typedef struct stos {
    struct stos* next;
    element* lista; 
} stos;

void Add_Empty_List(stos** s) {
    stos* nowy = new stos;
    nowy->lista = NULL;
    nowy->next = *s;
    *s = nowy;
}

void Delate_List(stos** s) {
    if (*s == NULL) return;
    stos* temp = *s;
    *s = (*s)->next;
    delete temp;
}

void Release_List(element* e) {
    if (e == NULL) return;
    Release_List(e->next);
    delete e;
}

void Release_Stos(stos* s) {
    if (s == NULL) return;
    Release_Stos(s->next);
    Release_List(s->lista);
    delete s;
}

void Add_el_to_list(stos* s, char value) {
    if (s == NULL) return;
    
    element* nowy = new element;
    nowy->value = value;
    nowy->next = s->lista;
    s->lista = nowy;
}

element* Copy_List(element* e) {
    if (e == NULL) return NULL;
    
    element* temp = new element;
    temp->value = e->value;
    temp->next = Copy_List(e->next);
    return temp;
}

void dwukropek(stos** s) {
    if (*s == NULL) {
        Add_Empty_List(s);
        return;
    }
    element* kopia_listy = Copy_List((*s)->lista);
    Add_Empty_List(s);
    (*s)->lista = kopia_listy;
}

void Switch_Top(stos** s) {
    if (*s == NULL || (*s)->next == NULL) return;
    stos* s1 = *s;
    stos* s2 = (*s)->next;
    s1->next = s2->next;
    s2->next = s1;
    *s = s2;
}
int List_To_Int(element* e, int wynik = 0, int pot = 1) {
    if (e == NULL) {
        return wynik;  
    }
    
    if (e->value >= '0' && e->value <= '9') {
        wynik = List_To_Int(e->next, wynik, pot * 10);  
        wynik += (e->value - '0') * pot;  
    } else {
        wynik = List_To_Int(e->next, wynik, pot);
    }
    
    return wynik;
}

void Add_last_char(element** e, char c) {
    if (*e == NULL) {
        *e = new element;
        (*e)->value = c;
        (*e)->next = NULL;
    } else {
        Add_last_char(&(*e)->next, c);
    }
}

element* Int_To_List(int n) {
    if (n == 0) return NULL;  
    element* wynik = new element;
    if (n < 0) {
        wynik->value = '0' + (-n % 10);
        wynik->next = Int_To_List(-n / 10);
        Add_last_char(&wynik, '-');
    } else {
        wynik->value = '0' + (n % 10);
        wynik->next = Int_To_List(n / 10);
    }
    return wynik;
}

element* Int_To_List2(int n) {
    if (n == 0){
        element* wynik = new element;
        wynik->value = '0';
        wynik->next = NULL;
        return wynik;
    }  
    
    element* wynik = new element;
    if (n < 0) {
        wynik->value = '0' + (-n % 10);
        wynik->next = Int_To_List(-n / 10);
        Add_last_char(&wynik, '-');
    } else {
        wynik->value = '0' + (n % 10);
        wynik->next = Int_To_List(n / 10);
    }
    return wynik;
}

stos* Find_El(stos* s, int n) {
    if (s == NULL || n < 0) return NULL;
    if (n == 0) return s;
    return Find_El(s->next, n-1);
}

void malpa(stos** s) {
    if (*s == NULL) return;
    int A = List_To_Int((*s)->lista);
    // int glebokosc_przed = ObliczGlebokosc(*s);

    // Print_List((*s)->lista);

    // cout << "--------------\n";
    // cout << A << "\n";
    // cout << "--------------\n";

    stos* temp = *s;
    *s = (*s)->next;
    delete temp;

    stos* n_ty = Find_El(*s, A);
    
    element* kopia = Copy_List(n_ty->lista);
    Add_Empty_List(s);
    (*s)->lista = kopia;
}

void Print_char_and_remove(stos **s){
    cout << (*s)->lista->value;
    Delate_List(s);
}

char Last_List_char(element** e) {
    if (*e == NULL) {
        return '\0';
    }
    
    if ((*e)->next == NULL) {
        return (*e)->value;
    }
    
    return Last_List_char(&(*e)->next);
}

void Remove_Last_char(element** e) {
    if (*e == NULL) return;
    if ((*e)->next == NULL) {
        delete *e;
        *e = NULL;
        return;
    }
    Remove_Last_char(&(*e)->next);
}

void Remove_First_char(element** e){
    if(*e == NULL) return;
    if((*e)->next == NULL){
        delete *e;
        *e = NULL;
        return;
    }
    (*e)->value = (*e)->next->value;
    Remove_First_char(&(*e)->next);
    
}

bool If_Minus(element *e){
    if(e == NULL){
        return false;
    }
    if(e->next == NULL){
        if(e->value == '-'){
            return true;
        }
        else{
            return false;
        }
    }
    return If_Minus(e->next);
}

void NNegation(stos **s){
    if (*s == NULL) return;
    if((*s)->lista == NULL){
        Add_el_to_list(*s,'-');
        return;
    }
    char c = Last_List_char(&(*s)->lista);
    if(c == '-'){
        Remove_Last_char(&(*s)->lista);
    }
    else{
        Add_last_char(&(*s)->lista, '-');

    }
}

void Abs(stos **s){
    if (*s == NULL || (*s)->lista == NULL) return;
    char c = Last_List_char(&(*s)->lista);
    if(c == '-'){
        Remove_Last_char(&(*s)->lista);
    }
}

void First_char_ascii_code(stos** s) {
    if (*s == NULL || (*s)->lista == NULL) {
        Add_Empty_List(s);
        return;
    }
    
    char c = (*s)->lista->value;
    Release_List((*s)->lista);
    
    if (c == 0) {
        (*s)->lista = NULL;
    } else {
        (*s)->lista = Int_To_List(static_cast<int>(c));
    }
}

void put_char_ascii(stos **s){
    if((*s) == NULL || (*s)->lista == NULL){
        return;
    }
    int temp = List_To_Int((*s)->lista);
    Release_List((*s)->lista);
    (*s)->lista = NULL;    
    char c = temp;
    if(temp < 0 || temp > 127){
        c = '\0';
    }
    Add_el_to_list(*s, c);
}

void split(stos **s){
    if((*s) == NULL){
        return;
    }
    int c = (*s)->lista->value;
    Remove_First_char(&(*s)->lista);
    Add_Empty_List(s);
    Add_el_to_list(*s,c);
}

void Find_Last(element** e, element* temp) {
    if (*e == NULL) {
        *e = Copy_List(temp);
    } else if ((*e)->next == NULL) {
        (*e)->next = Copy_List(temp);
    } else {
        Find_Last(&(*e)->next, temp);
    }
}

void hashtag(stos** s) {
    if (*s == NULL || (*s)->next == NULL) return;

    
    element* lista_A = (*s)->lista;
    element* lista_B = (*s)->next->lista;

    if (lista_B == NULL) {
        (*s)->next->lista = Copy_List(lista_A);
    } else {
        Find_Last(&(*s)->next->lista, lista_A);
    }

    
    stos* temp = *s;
    *s = (*s)->next;
    Release_List(temp->lista);
    delete temp;
}

void logic_negation(stos **s) {
    if (*s == NULL) {
        Add_Empty_List(s);
        Add_el_to_list(*s, '0'); 
        return;
    }
    if((*s)->lista == NULL){
        Add_el_to_list(*s, '1'); 
        return;
    }

    bool is_single_zero = false;
    
    
    if ((*s)->lista != NULL) {
        is_single_zero = ((*s)->lista->value == '0' && (*s)->lista->next == NULL);
    }

    
    Release_List((*s)->lista);
    (*s)->lista = NULL;

    
    if (is_single_zero) {
        Add_el_to_list(*s, '1');
    } else {
        Add_el_to_list(*s, '0');
    }
}

element* reverse(element* e, element* prev = NULL) {
    if (e == NULL) return prev;
    element* next = e->next;
    e->next = prev;
    return reverse(next, e);
}

bool All_Null(element *e){
    if(e==NULL){
        return true;
    }
    if(e->next==NULL && e ->value == '0'){
        return true;
    }
    if(e->value != '0' && e->value != '-'){
        return false;
    }
    return All_Null(e->next);
}

bool Is_Minus(element *e){
    if(e==NULL){
        return false;
    }
    if(e->next == NULL && e->value == '-'){
        return true;
    }
    return Is_Minus(e->next);
}

int list_len(element *e) {
    if (e == NULL) {
        return 0;
    }
    return 1 + list_len(e->next);
}


element* no_zero_and_minus(element* e) {
    if (e == nullptr) {
        return nullptr;
    }

    e->next = no_zero_and_minus(e->next);

    if (e->next == nullptr && (e->value == '0' || e->value == '-')) {
        delete e;
        return nullptr;
    }

    return e;
}

bool Is_Equal(element *e1, element *e2){
    if(e1->next == NULL || e2->next == NULL){
        if(e1->value == e2->value){
            return true;
        }
        else{
            return false;
        }
    }
    if(e1->value == e2->value){
        return Is_Equal(e1->next, e2->next);
    }
    else{
        return false;
    }

}

bool Is_Bigger(element *e1, element *e2) {
    int len1 = list_len(e1);
    int len2 = list_len(e2);
    if (len1 > len2) return true;
    if (len1 < len2) return false;
    if (e1 == NULL || e2 == NULL) return false;
    if (e1->value > e2->value) return true;
    if (e1->value < e2->value) return false;
    return Is_Bigger(e1->next, e2->next);
}
void Print_List(element* e) {
    if (e == NULL) return;
    cout << e->value;
    Print_List(e->next);
}

void equal(stos **s){
    if(*s == NULL || (*s)->next  == NULL){
        return;
    }
    element *lista1 = (*s)->lista;
    element *lista2 = (*s)->next->lista;
    

    if(All_Null(lista1) == true && All_Null(lista2) == true){
        Delate_List(s);
        Delate_List(s);
        Add_Empty_List(s);
        Add_el_to_list(*s, '1');
        return;
    }
    else{
        bool znak1 = Is_Minus(lista1);
        bool znak2 = Is_Minus(lista2);

        if(znak1 != znak2){
            Delate_List(s);
            Delate_List(s);
            Add_Empty_List(s);
            Add_el_to_list(*s, '0');
            return;
        }
        else{
            element* final_lista1 = no_zero_and_minus(lista1);
            element *final_lista2 = no_zero_and_minus(lista2);
            int l1_len = list_len(final_lista1);
            int l2_len = list_len(final_lista2);
            // Print_List(final_lista1);
            // cout << "\n";
            // Print_List(final_lista2);
            // return;
            if(l1_len != l2_len){
                Delate_List(s);
                Delate_List(s);
                Add_Empty_List(s);
                Add_el_to_list(*s, '0');
                return;
            }
            if(Is_Equal(final_lista1, final_lista2)){
                Delate_List(s);
                Delate_List(s);
                Add_Empty_List(s);
                Add_el_to_list(*s, '1');
                return;
            }
            else{
                Delate_List(s);
                Delate_List(s);
                Add_Empty_List(s);
                Add_el_to_list(*s, '0');
                return;
            }
        }

    }
}

void bigger(stos **s){
    if(*s == NULL || (*s)->next  == NULL){
        return;
    }
    element *lista1 = (*s)->lista;
    element *lista2 = (*s)->next->lista;
    

    if(All_Null(lista1) == true && All_Null(lista2) == true){
        Delate_List(s);
        Delate_List(s);
        Add_Empty_List(s);
        Add_el_to_list(*s, '0');
        return;
    }
    else{
        bool znak1 = Is_Minus(lista1);
        bool znak2 = Is_Minus(lista2);

        if(znak1 != znak2){
            if(znak1 == false && znak2 == true){
                Delate_List(s);
                Delate_List(s);
                Add_Empty_List(s);
                Add_el_to_list(*s, '1');
                return;
            }
            else{
                Delate_List(s);
                Delate_List(s);
                Add_Empty_List(s);
                Add_el_to_list(*s, '0');
                return;
            }
        }
        else{
            element* final_lista1 = no_zero_and_minus(lista1);
            element *final_lista2 = no_zero_and_minus(lista2);
            element *final_final_lista1 = reverse(final_lista1);
            element *final_final_lista2 = reverse(final_lista2);

            if(Is_Equal(final_final_lista1,final_final_lista2)){
                    Delate_List(s);
                    Delate_List(s);
                    Add_Empty_List(s);
                    Add_el_to_list(*s, '0');
                    return;
            }

            // bool result = Is_Bigger(final_final_lista1, final_final_lista2);
            if (znak1 && znak2){
                if(Is_Bigger(final_final_lista1, final_final_lista2)){
                    Delate_List(s);
                    Delate_List(s);
                    Add_Empty_List(s);
                    Add_el_to_list(*s, '0');
                    return;
                }
                else{
                    Delate_List(s);
                    Delate_List(s);
                    Add_Empty_List(s);
                    Add_el_to_list(*s, '1');
                    return;
                }
            }
            
            // if(l1_len != l2_len){
            //     Delate_List(s);
            //     Delate_List(s);
            //     Add_Empty_List(s);
            //     Add_el_to_list(*s, '0');
            //     return;
            // }
            if(Is_Bigger(final_final_lista1, final_final_lista2)){
                Delate_List(s);
                Delate_List(s);
                Add_Empty_List(s);
                Add_el_to_list(*s, '1');
                return;
            }
            else{
                Delate_List(s);
                Delate_List(s);
                Add_Empty_List(s);
                Add_el_to_list(*s, '0');
                return;
            }
        }

    }
    
}

void skok_w_krok(stos **s, int *index){
    element * e = (*s)->lista;

    int T = List_To_Int(e);

    Delate_List(s);
    

    element * list = (*s)->lista;
    Delate_List(s);
    if(list != NULL && list->value != '0'){
        *index = T - 1;
    }
    Release_List(e);
}

element * sum_from_lists(element *e1, element *e2, int add , bool znak1, bool znak2, element ** wynik){
    if(e1 == NULL && e2 == NULL && add == 0){
            return *wynik;
    }
    int c1, c2;
    if(e1 != NULL){
        c1 = e1->value-'0';
    }
    else{
        c1 = 0; 
    }
    if(e2  != NULL){
        c2 = e2->value-'0';
    }
    else{
        c2 = 0; 
    }

    int suma = c1 + c2 + add;
    char cyfra_wynik = '0' + (suma%10);
    add = suma / 10;
    Add_last_char(wynik,cyfra_wynik);

    element *t1 ; 
    element *t2 ;
    if(e1 != NULL){
        t1 = e1->next;
    }
    else{
        t1 = NULL;
    }

    if(e2 != NULL){
        t2 = e2->next;
    }
    else{
        t2 = NULL;
    }

    return sum_from_lists(t1, t2, add, znak1, znak2, wynik);
}

element* subtract_lists(element* e1, element* e2, int borrow, element** wynik) {
    if(e1 == NULL && e2 == NULL && borrow == 0){
        return *wynik;
    }

    int c1, c2;
    if(e1 != NULL){
        c1 = e1->value-'0';
    }
    else{
        c1 = 0; 
    }
    if(e2 != NULL){
        c2 = e2->value-'0';
    }
    else{
        c2 = 0; 
    }

    int roznica = c1 - c2 - borrow;
    borrow = 0;
    if(roznica < 0){
        roznica += 10;
        borrow = 1;
    }

    char cyfra_wynik = '0' + roznica;
    Add_last_char(wynik, cyfra_wynik);

    element *t1; 
    element *t2;
    if(e1 != NULL){
        t1 = e1->next;
    }
    else{
        t1 = NULL;
    }
    if(e2 != NULL){
        t2 = e2->next;
    }
    else{
        t2 = NULL;
    }

    return subtract_lists(t1, t2, borrow, wynik);
}

void suma(stos **s) {
    if(*s == NULL || (*s)->next == NULL) {
        return;
    }
    element *lista2 = (*s)->lista;       
    element *lista1 = (*s)->next->lista; 

    bool znak1 = Is_Minus(lista1);
    bool znak2 = Is_Minus(lista2);

    
    element *ns1 = no_zero_and_minus(Copy_List(lista1));
    element *ns2 = no_zero_and_minus(Copy_List(lista2));

    element *wynik = NULL;

    if(znak1 == znak2) { 
        sum_from_lists(ns1, ns2, 0, znak1, znak2, &wynik);
        if(znak1 ==true && znak2 ==true ) { 
            wynik = no_zero_and_minus(wynik);
            Add_last_char(&wynik, '-');
            
        }
        wynik = reverse(wynik);
    }
    else { 
        element *rev1 = reverse(Copy_List(ns1));
        element *rev2 = reverse(Copy_List(ns2));
        
        bool abs1_wieksze = Is_Bigger(rev1, rev2);
        
        Release_List(rev1);
        Release_List(rev2);

        if(abs1_wieksze) {
            subtract_lists(ns1, ns2, 0, &wynik);
            if(znak1 == true) {
                wynik = no_zero_and_minus(wynik);
                Add_last_char(&wynik, '-');
            }
            else{
                wynik = no_zero_and_minus(wynik);
            }
           
            wynik = reverse(wynik);
        }
        else {
            subtract_lists(ns2, ns1, 0, &wynik);
            if(znak2 == true) {
                wynik = no_zero_and_minus(wynik);
                Add_last_char(&wynik, '-');
            }
            else{
                wynik = no_zero_and_minus(wynik);
            }
            
            wynik = reverse(wynik);
        }
    }

    element *wynik_final = reverse(wynik);

    if(All_Null(wynik_final)) {
        Release_List(wynik_final);
        wynik_final = Int_To_List2(0);
    }
    Delate_List(s);
    Delate_List(s);
    Add_Empty_List(s);
    (*s)->lista = wynik_final;

}


void Print_Stos(stos* s, int current_depth) {
    if (s == NULL) return;
    Print_Stos(s->next, current_depth + 1);
    cout << current_depth << ": ";
    Print_List(s->lista);
    cout << endl;
}

void Print_Stos_exe(stos* s) {
    Print_Stos(s, 0);
}


int main() {
    char instrukcje[20002];
    stos* st = NULL;
    
    cin.getline(instrukcje, 20002);

    int index = 0;
    while (instrukcje[index] != '\0' && instrukcje[index] != '\n') {
        switch (instrukcje[index]) {
            case '\'':
                Add_Empty_List(&st);
                break;
            case ',':
                Delate_List(&st);
                break;
            case ':':
                dwukropek(&st);
                break;
            case ';':
                Switch_Top(&st);
                break;
            case '@':
                malpa(&st);
                break;
            case '&':
                Print_Stos_exe(st);
                break;
            case '.':
                char c;
                cin >> c;
                Add_el_to_list(st, c);
                break;
            case '>':
                Print_char_and_remove(&st);
                break;
            case '-':
                NNegation(&st);
                break;
            case '^':
                Abs(&st);
                break;
            case '[':
                First_char_ascii_code(&st);
                break;
            case ']':
                put_char_ascii(&st);
                break;
            case '$':
                split(&st);
                break;
            case '#':
                hashtag(&st);
                break;
            case '~': {
                Add_Empty_List(&st);
                element* num_list = Int_To_List2(index);
                if (st != NULL) {
                    st->lista = num_list;
                }
                break;
            }
            case '!':
                logic_negation(&st);
                break;
            case '=':
                equal(&st);
                break;
            case '<':
                bigger(&st);
                break;
            case '?':
                skok_w_krok(&st, &index);
                break;
            case '+':
                suma(&st);
                break;
            default:
                if (st == NULL) {
                    Add_Empty_List(&st);
                }
                Add_el_to_list(st, instrukcje[index]);
                break;
        }
        index++; 
    }
    
    Release_Stos(st);
    return 0;
}