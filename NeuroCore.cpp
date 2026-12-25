#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <type_traits>
double sum(std::vector<double> entry){
	double suma = 0;
	for(int i=0;i<entry.size();i++){
		suma+=entry[i];
	}
	return suma;
}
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
std::vector<std::vector<std::vector<double>>> cpr(int fil, int col,std::vector<std::vector<double>> entry){
	uint64_t semilla = 1798235580000;
	for(int f=0;f<fil;f++){
		for(int c=0;c<col;c++){
			entry[cc][f][c] = radom(-1.0,1.0,semilla);
		}
	}
	return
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
			int filas = c_completa[cc].size();
			int columnas = c_completa[cc][0].size();
			std::vector<std::vector<double>> provicional = cpr()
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
		}else if constexpr(std::is_same_v<T, std::vector<double>>){
			for(int i=0;i<entry.size();i++){
				if(entry[i] <= 0){entry[i] = 0;}
			}	
		}
		return entry;
	}
	// DERIVADAS
	std::vector<double> relu_derivada(std::vector<double> entry){
		for(int i=0;i<entry.size();i++){
			if(entry[i] <= 0){
				entry[i] = 0;
			}else{entry[i] = 1;}
		}		
		return entry;
	}
	std::vector<double> lineal_derivada(std::vector<double> entry){
		for(int i=0;i<entry.size();i++){
			entry[i] = 1;
		}
		return entry;
	}
	// ENTRENAR
	void entrenar(std::vector<double> prediccion,double lr){ //LR = LEARNING RATE
		std::vector<double> procesado = procesar();
//		CONSEGUIR EL ERROR
		std::vector<double> errores = {};
		for(int i=0;i<salidas.size();i++){
			double error_actual = prediccion[i] - esperadas[i];
			errores.push_back(error_actual);
		}

//		CONSEGUIR DERIVADAS
		std::vector<std::vector<double>> derivada_ne = 0;
		if(funcion == "ReLU"){
			derivada_ne = relu_derivada(procesado);
		}else if(funcion == "LINEAL"){
			derivada_ne = lineal_derivada(procesado);
		}

//		CONSEGUIR DELTA FINAL
		std::vector<double> deltas_salidas;
		for(int i=0;i<prediccion.size();i++){
			double delta_actual = (prediccion[i] - esperadas[i]) * derivada_ne[i];
			deltas_salidas.push_back(delta_actual);
		}
//		CONSEGUIR DELTAS DE CAPAS DE ATRAS
		std::vector<double> sumado = {};
		std::vector<double> pre_suma = {};
		std::vector<double> capa_deltas_siguientes = deltas_salidas;
		double actual = 0;
		for(int cc=c_completas.size()-2;cc>0;cc--){
			for(int f=n_xcapa.size()-1;f>0;f--){
				double delta_actual = 0;
				for(int c=deltas_siguientes.size()-1;c>0;c--){
					double error_prop = 0.0;
					error_prop = c_completas[cc+1][c][f] * deltas_siguientes[f];
					pre_suma.push_back(error_prop);
				}
				actual = sum(pre_suma) * derivada_ne[f];
				sumado.push_back(actual);
				pre_suma.clear();
			}
		}
	}
};
int main(){
	return 0;
}









