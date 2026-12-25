#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <type_traits>

uint64_t elevar(uint64_t a, int b){
	uint64_t a2 = a;
	if(b <= 0) return 1;
	for(int i = 0; i < b; i++){
		a *= a2;
	}
	return a;
}
uint64_t x = 0;
double radom(float min, float max, uint64_t semilla){
        uint64_t a = 1103515245;
        uint64_t c = 12345;
	static uint64_t m = 0;
	static int ini = 0;
	if(ini != 0){
		ini = 1;
		m = elevar(2,32);
		x = semilla;
	}
	x = (a * x + c) % m;
	double randint = min + ((double)x / m) * (max - min);
	return randint;
}
std::vector<std::vector<std::vector<double>>> cpr(int fil, int col,std::vector<std::vector<std::vector<double>>> entry){
	uint64_t semilla = 1798235580000;
	for(int f=0;f<fil;f++){
		for(int c=0;c<col;c++){
			entry[f][c] = radom(-1,1,semilla);
		}
	}
}
class network{
private:
	std::vector<std::vector<std::vector<double>>> c_completa;
	int c_pesos;
	std::string funcion;
	std::vector<double> entradas;
	std::vector<double> esperadas;
	std::vector<double> sesgos;
	std::vector<double> n_xcapa;
public:
	network(std::vector<std::vector<std::vector<double>>> c_c,
 	int c_p, std::string func, std::vector<double> ent, std::vector<double> esp,std::vector<double> ses,
	std::vector<double> nxc){
		c_completa = c_c;c_pesos = c_p;funcion = func;entradas = ent; esperadas = esp;sesgos = ses;
		n_xcapa = nxc;
}
	//FUNCIONES//
	void colocar_pesos(){
		for(int cc=0;cc<c_completa;cc++){
			std::vector<double> p_colocados = cpr(n_xcapa[cc],c_pesos);
			c_completa.push_back(p_colocados);
		}
	}
	std::vector<double> procesar(){
		std::vector<double> salida_actual = entradas;
		for(int cc = 0; cc < c_completa.size();cc++){
			std::vector<double> final = {};
			for(int f = 0; f < n_xcapa[cc];f++){
				double actual = 0;
				for(int c = 0; c < c_pesos;c++){
					actual += c_completa[cc][f][c] * salida_actual[c];
				}
				actual += sesgos[cc];
				if(funcion == "ReLU"){actual = relu(actual);}
				final.push_back(actual);
			}
			salida_actual = final;
		}
		return salida_actual;
	}
	// ACTIVACION
	template <typename T>
	T relu(T entry){
		if constexpr(std::is_same_v<T, double>){
			if(entry <= 0){entry = 0;}
		}
		return entry;
	}
	// DERIVADAS
	std::vector<double> relu_derivada(std::vector<double>){
		
	}
	// ENTRENAR

};
int main(){
	return 0;
}









