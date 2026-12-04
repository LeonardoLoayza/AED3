#include <iostream>
#include <set>

struct dato{	
	std::pair<int,int> pos; 
	mutable int val; 
	dato(int i, int j, int v){
		pos.first=i;
		pos.second=j;
		val=v; 
	}
	
	bool operator<(const dato& otro)const {
		return pos < otro.pos; 
	}
};

class SparseSet{
private: 
	std::set<dato> matriz; 
	int filas;
	int cols; 
	
	bool verificarIndice(int i, int j){
		return i<filas && j<cols && i>=0 && j>=0 ; 
	}
	
public:
	struct cascaron{
		int i; 
		int j;
		SparseSet *M; 
		cascaron(int _i, int _j,SparseSet * m){
			i=_i; 
			j=_j; 
			M=m; 
		}
		
		cascaron& operator=(int v){
			M->set(i,j,v); 
			return *this; 
		}
		
		operator int(){
			return M->get(i,j); 
		}
		
	};
	
	cascaron operator()(int i,int j){
		return cascaron(i,j, this);
	}
	
		
	SparseSet(int i, int j){
		filas=i; cols=j;
	}
		
	void set(int i, int j, int v){
		if(!verificarIndice(i,j)) return;
		
		if(v==0){
			matriz.erase(dato(i,j,0));
			return; 
		}
		
		auto res = matriz.insert(dato(i,j,v));
		// res.first es el iterador 
		// res.second es el booleano que dice si logro insertar un nuevo elem
		// res.second == false, es porque existia  ya el elemento 
		if(!res.second){
			res.first->val=v;
		}
		return;
	}
		
	int get(int i, int j){
		if(!verificarIndice(i,j)) return 0; 
		
		//solo buscamos usando i,j por el operator 
		auto it = matriz.find(dato(i,j,0));
		
		// no existe porque en los iteradores 
		// cuando llega al end es un lugar no valido 
		if(it==matriz.end()) return 0; 
		
		return it->val;
	}
	void print(){
		for(int x=0;x<filas;x++){
			for(int y=0;y<cols;y++){
				std::cout<<get(x,y)<<" ";
			}
			std::cout<<"\n";
		}
		std::cout<<"\n";
	}
};


int main() {
	std::cout << "=== INICIO DE LA DEPURACION ===\n\n";
	
	// BREAKPOINT 1: Crear la matriz. 
	// Observa en las variables locales: filas = 3, cols = 3, matriz.size() = 0
	SparseSet M(3, 3);
	
	std::cout << "--- 1. Insercion con operador () ---\n";
	// BREAKPOINT 2: Entrar con 'Step Into' (F11/F10) aqui.
	// Veras como se crea un 'cascaron' y luego llama a M.set(0, 1, 10).
	M(0, 1) = 10;
	
	// Asignaciones directas adicionales
	M(1, 2) = 25;
	M(2, 0) = 40;
	
	std::cout << "Estado de la matriz tras insertar 3 elementos:\n";
	M.print(); // Deberia mostrar los valores en (0,1), (1,2) y (2,0)
	
	std::cout << "\n--- 2. Modificacion de un elemento existente ---\n";
	// BREAKPOINT 3: Observa la respuesta de insert en set().
	// Como (0, 1) ya existe, 'inserto' sera false y modificara 'it->val' mediante 'mutable'.
	M(0, 1) = 99;
	
	std::cout << "\n--- 3. Lectura implícita mediante cascaron ---\n";
	// BREAKPOINT 4: Revisa 'Step Into'. 
	// Evaluara operator int() del cascaron, invocando M.get(1, 2).
	int valor1 = M(1, 2); 
	int valor2 = M(2, 2); // Esta celda no existe -> debe retornar 0
	
	std::cout << "Valor en (1,2): " << valor1 << " (Esperado: 25)\n";
	std::cout << "Valor en (2,2): " << valor2 << " (Esperado: 0)\n";
	
	std::cout << "\n--- 4. Eliminacion asignando cero (0) ---\n";
	// BREAKPOINT 5: Inspecciona 'matriz.size()' antes y despues de esta linea.
	// Al asignar 0, 'set()' ejecutara 'matriz.erase()', reduciendo el tamaño del set.
	M(1, 2) = 0;
	
	std::cout << "Estado final de la matriz:\n";
	M.print();
	
	std::cout << "\n=== FIN DE LA DEPURACION ===\n";
	return 0;
}
