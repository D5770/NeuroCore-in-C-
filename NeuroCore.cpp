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
		x = semilla
	}
	x = (a * x + c) % m;
	double randint = min + ((double)x / m) * (max - min);
	return randint;
}
class network{
private:
	std::vector<std::vector<std::vector<double>>> c_completa;
	int c_neuronas;
	int c_pesos;
	std::string funcion
	std::vector<double> entradas;
	std::vector<double> esperadas;
	std::vector<double> sesgos;
public:
	network(std::vector<std::vector<std::vector<double>>> c_c,
	int c_n, int c_p, std::string func, std::vector<double> ent, std::vector<double> esp,std::vector<double> ses){
		c_completa = c_c; c_neuronas = c_n; c_pesos = c_p;funcion = func;entradas = ent; esperadas = esp;sesgos = ses;
	}
	//FUNCIONES//
	std::vector<double> procesar(){
		std::vector<double> salida_actual = entradas;
		for(int cc = 0; cc < c_completa;cc++){
			std::vector<double> final = {};
			for(int f = 0; f < c_neuronas;f++){
				double actual = 0;
				for(int c = 0; c < c_pesos;c++){
					actual += c_cápas[cc][f][c] * salida_actual[c];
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












