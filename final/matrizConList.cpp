#include <iostream>
#include <list>
using namespace std;

struct Node {
	int row, col, value;
};

class SMatrix {
private:
	int rows, cols;
	list<Node> data;
	
public:
	SMatrix(int r, int c) : rows(r), cols(c) {}
	
	void set(int row, int col, int value);
	int  get(int row, int col);
	void print();
	
	
	
};

void SMatrix::set(int row, int col, int value) {
	for(auto it=data.begin();it!=data.end();it++){
		//Exist
		if(it->row==row && it->col==col){
			if(value==0)
				data.erase(it);
			else
				it->value=value; 
			return; 
		}
	}
	
	//case not found 
	if(value!=0){
		data.push_back({row,col,value});
	}
	return; 
}

int SMatrix::get(int row, int col) {
	// pendiente
	for(auto it=data.begin();it!=data.end();it++){
		if(it->row==row && it->col==col){
			return it->value; 
		}
	}
	
	return 0;
}

void SMatrix::print() {
	
	cout << "---\n";
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++)
			cout << get(i, j) << " ";
		cout << endl;
	}
	cout << "---\n";
}

int main() {
	SMatrix m(4, 4);
	
	m.set(0, 1, 5);
	m.set(1, 3, 8);
	m.set(3, 2, 7);
	m.set(2, 0, 3);
	
	m.set(0, 1, 99);
	m.set(3, 2, 11);
	
	m.set(0, 3, 42);
	m.set(1, 1, 17);
	
	m.set(1, 3, 0);
	m.set(2, 0, 0);
	
	m.print();
	
	cout << m.get(0, 1) << endl;
	cout << m.get(3, 2) << endl;
	
	cout << m.get(2, 2) << endl;
	cout << m.get(3, 3) << endl;
	
	return 0;
}
