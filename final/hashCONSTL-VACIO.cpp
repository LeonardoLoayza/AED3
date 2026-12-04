
#include <iostream>
#include <algorithm>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include <forward_list>


template<class T> 
class VectorAdaptor{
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

	T* get(const T& id) {}
	void print() {}
	bool empty(){}
};


struct HashFunction{
	int operator()(int v){
		return v;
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

int main(){
}
