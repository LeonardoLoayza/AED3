#include <iostream>
#include <algorithm>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include <forward_list>

#include <cassert>

template<class T> 
class VectorAdapter{
private:
	std::vector<T> data; 
public:
	void ins(T x){
		data.push_back(x); 
	}
	bool rem(T x){
		int n=data.size(); 
		for(int i=0;i<n;++i){
			if(data[i]==x){
				std::swap(data[i], data[n-1]);
				data.pop_back(); 
				return true; 
			}
		}
		return false; 
	}
			
	bool find(T x){
		int n=data.size(); 
		for(int i=0;i<n;++i)
			if(data[i]==x) return true; 
		return false; 
	}
		
	T* get(const T& id) {
		for(int i=0;i<data.size();++i){
			if(data[i]==id) // retornamos un puntero al elemento data[i]
				return &data[i]; 
		}
		return nullptr; 
	}
	void print() {
		for(int i=0;i<data.size();i++){
			std::cout<<data[i]<<" "; 
		}
		std::cout << "\n";
	}
	bool empty(){
		return data.empty(); 
	}
};


struct HashFunction{
	int operator()(int v){
		return v;
	}
};
template<class T> 
class ListAdaptor{
private: 
	std::list<T> l; 
public: 
	void ins(const T& x){
		l.push_back(x);
	}
	
	// si no esta en end, es porque si lo hallo 
	// erase recibe un it, remove recibe un int 
	bool rem(const T& x){
		auto it=std::find(l.begin(),l.end(),x);
		if(it!=l.end()) 
		{
			l.erase(it); 
			return true; 
		}
		return false; 
	}
	
	bool find(const T& x){
		auto it=std::find(l.begin(),l.end(),x);
		if(it==l.end()) 
			return false; 
		return true; 
	}
		
	// &it retorna el address del iterador 
	// it retorna el iterador 
	// *it retorna el elemento T de la lista 
	// &(*it) da el memory address del elemento T de la list 
	T*get(const T& x){
		auto it=std::find(l.begin(),l.end(),x); 
		if(it != l.end()) // a.k.a si es valido 
			return &(*it); 
		return nullptr; 
	}
	void print(){
		for(auto it=l.begin();it!=l.end();it++){
			std::cout<<*it<<" "<<std::endl;
		}
	}
	
	bool empty(){
		return l.empty(); 
	}
};

template<class T> 
class CSet{
private: 
	std::set<T> arbolito; 
public: 
	bool ins(const T &x){
		arbolito.insert(x); 
		return true; 
	}
	// auto a=arbolito.erase(x); 
	bool rem(const T&x){
		auto it = arbolito.find(x); 
		if( it != arbolito.end() ){
			arbolito.erase(it);
			return true; 
		}
		return false; 
	}
	
	bool find(const T& v){
		auto it=arbolito.find(v);
		if(it!=arbolito.end())return true;
		return false;
	}
		
	T* get(const T& x){
		auto it=arbolito.find(x); 
		if(it!=arbolito.end()){
			return &(*it);
		}
	}	
		
	void print()const{
		for(auto it=arbol.begin();it!=arbol.end();++it){
			std::cout<<*it<<"  ";
		}
	}
	bool empty()const{
		return arbol.empty();
	}
};
template <class T>
class DequeAdaptador{
private:
	std::deque<T>dq;
public:
	void ins(const T& v){
		dq.push_back(v);
	}
		
	bool rem(const T& v){
		auto it=std::find(dq.begin(),dq.end(),v);
		if(it!=dq.end()){
			dq.erase(it);
			return true;
		}
		return false;
	}
	bool find(const T& v){
		auto it=std::find(dq.begin(),dq.end(),v);
		if(it!=dq.end())return true;                //lo encuentra devuele 1 sino devuelve o
		return false;
	}
		
	T* get(const T& key){
		auto it=std::find(dq.begin(),dq.end(),key);
		if(it!=dq.end())return &(*it);    //it es objeto complejo por eso retornamos esto
		return nullptr;
	}
	void print()const{
		for(auto it=dq.begin();it!=dq.end();++it){
			std::cout<<*it<<"  ";
		}
	}
	bool empty()const{
		return dq.empty();
	}
};


template <class T>
class ForwardListAdaptador{
private:
	std::forward_list<T>ls; 
	
public:
	void ins(const T& v){
		ls.push_front(v);
	}
	bool rem(const T& v){
		auto it=std::find(ls.begin(),ls.end(),v);
		if(it!=ls.end()){
			std::swap(*it,ls.front());
			ls.pop_front();
			return true;
		}
		return false;
	}
	bool find(const T& v){
		auto it=std::find(ls.begin(),ls.end(),v);
		if(it!=ls.end()) return true;
		return false;
	}
				
	T* get(const T& key){
		auto it=std::find(ls.begin(),ls.end(),key);
		if(it!=ls.end()) return &(*it);
		return nullptr;
	}
	void print()const{
		for(auto it=ls.begin();it!=ls.end();++it){
			std::cout<<*it<<"  ";
		}
	}
	bool empty()const{
		return ls.empty();
	}
};

template <class T>
struct Node{
	Node* next;
	T valor;
	Node(T v){
		valor=v;
		next=nullptr;
	}
};

template <class T>
class ListaSimple{
private:
	Node<T> *head;
public:
	ListaSimple(){
		head=nullptr;
	}
	~ListaSimple(){
		for(Node <T>**p=&head;*p;){
			Node<T>*aux=*p;
			*p=(*p)->next;
			delete aux;
		}
	}
	void push_front(T v){
		Node <T>*nuevo=new Node<T>(v);
		if(!head){ // vacio 
			head=nuevo;
			return;
		}
		nuevo->next=head;
		head=nuevo;
	}
	void pop_front(){
		Node <T>**p=&head;
		if(!(*p)) 
			return;
		Node <T>*sg=*p;
		*p=(*p)->next;
		delete sg;
		sg=nullptr;  
	}
	bool find(T v){
		Node <T>**p;
		for(p=&head;*p;p=&((*p)->next)){
			if((*p)->valor==v)return true;
		}
		return false;
	}
	bool empty()const{
		if(!head)return true;
		return false;
	}
	bool remove(T v){
		for (Node<T>** p = &head; *p; p = &((*p)->next)){
			if ((*p)->valor == v){
				Node<T>* aux = *p;
				*p = (*p)->next;
				delete aux;
				return true;
			}
		}
		return false;
	}
					
	T* get_pointer(T v) {
		for (Node<T>** p = &head; *p; p = &((*p)->next)) {
			if ((*p)->valor == v) {
				return &((*p)->valor); // Devolvemos la dirección de memoria del valor
			}
		}
		return nullptr; // Si no lo encuentra, devuelve nulo
	}
	void print() const {
		// Usamos un puntero simple para recorrer sin borrar
		for (Node<T>* actual = head; actual != nullptr; actual = actual->next) {
			std::cout << actual->valor << " -> "; 
		}
	}
};

template <class T>
class ListMiaAdaptador{
private:
	ListaSimple<T> klist; 
public:
	void ins(const T& v){
		klist.push_front(v);
	}
	bool rem(const T& v){
		return klist.remove(v);
	}
	bool find(const T& v){
		return klist.find(v);
	}
				
	T* get(const T& key){
		return klist.get_pointer(key);
	}
		void print()const{
			klist.print();
		}
		bool empty()const{
			return klist.empty();
		}
};


template<class Tipo, class Adaptador, class FunctionHash, unsigned long Z>
class CHash{
private:
	Adaptador * table; // vector * table , for instance 
	FunctionHash hash_function;  
public: 
	CHash(){
		table = new Adaptador[Z];
	}
	~CHash(){
		delete[] table; 
	}
	void insertar(Tipo x) {
		unsigned long int index=hash_function(x)%Z;
		table[index].ins(x); 
	}
	
	void remover(Tipo x) {
		unsigned long int index=hash_function(x)%Z; 
		table[index].rem(x); 
	}
	
	Tipo* find(const Tipo & key) {
		unsigned long int index = hash_function(key) % Z;
		return table[index].get(key); // i dont get this 
	}
		
	void print_hash_table() {
		for(int i=0;i<Z;i++){
			if(!table[i].empty()){
				std::cout<<"["<<i<<"]: ";
				table[i].print();
				std::cout<<std::endl; 
			}
		}
	}
};




int main() {
	
}
