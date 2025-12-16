#include <iostream>
#include <stdio.h>
#include <math.h>
//#include <stdlib.h>
#include <vector>
//#include <fstream>

using namespace std;

//pi
const double pi=4*atan(1);

//pro prave strany pro puvodni ulohu
double f11(double x,double z2){
	x=0;
	double f1=z2+x;
	return f1;
}

double f12(double x, double z1){
	double f2=8*cos(4*x)+sin(2*x)*sin(2*x)-7*z1;
	return f2;
}

//prave strany pro ulohu ve variacich
double f21(double x,double z2){
	x=0;
	double f1=z2+x;
	return f1;
}

double f22(double x, double z1){
	x=0;
	double f2=-7*z1+x;
	return f2;
}

//struktura pro "multi" vystup 
struct data {
	vector<double> nezavislaPromenna; 
	vector<double> zavislaPromenna; //hodnoty y
	vector<double> derivaceZavProm; //hodnoty y'
};


//metoda Runge Kutta 4. radu
data rungeKutta(double pocatecniPoloha, double pocatecniDerivace, int pocetKroku, double (*f1)(double x,double z2), double (*f2)(double x,double z1)){	//pro ODR 2. radu
	double h=(pi/2)/pocetKroku;
	vector<double> x(1,0);
	vector<double> z1(1,pocatecniPoloha);
	vector<double> z2(1,pocatecniDerivace);
	for(int i=0;x[i]<=(pi/2);i++){
		double K11=(*f1)(x[i],z2[i]);
		double K12=(*f2)(x[i],z1[i]);

		double K21=(*f1)(x[i]+0.5*h,z2[i]+0.5*h*K12);
		double K22=(*f2)(x[i]+0.5*h,z1[i]+0.5*h*K11);

		double K31=(*f1)(x[i]+0.5*h,z2[i]+0.5*h*K22);
		double K32=(*f2)(x[i]+0.5*h,z1[i]+0.5*h*K21);

		double K41=(*f1)(x[i]+h,z2[i]+h*K32);
		double K42=(*f2)(x[i]+h,z1[i]+h*K31);

		z1.push_back(z1[i]+(1.0/6)*h*(K11+2*K21+2*K31+K41));
		z2.push_back(z2[i]+(1.0/6)*h*(K12+2*K22+2*K32+K42));
		x.push_back(x[i]+h);
		//cout<<x[i]<<" "<<z1[i]<<"\n";
	}
	data funkce; 
	funkce.nezavislaPromenna=x;
	funkce.zavislaPromenna=z1;
	funkce.derivaceZavProm=z2;
	return funkce;
}

//metoda strelby resena pomoci Newtonovy metody
data metodaStrelby(double polohaA, double derivaceB, int pocetKroku, double presnost){
	double alfa=0.0; //pocatecni nastaveni parametru alfa
	data funkce;
	double F;
	double Fderivace;
	int citac=0;
	do{
		funkce=rungeKutta(polohaA,alfa,pocetKroku,&f11,&f12);
		F=(funkce.derivaceZavProm.back())-derivaceB;
		Fderivace=rungeKutta(0.0, 1.0, pocetKroku,&f21,&f22).zavislaPromenna.back();
		cout<<"derivace F je: "<<Fderivace<<endl;
		alfa-=pow(Fderivace,-1)*F;
		citac++;
	}while(fabs(F)>presnost);
	cout<<"Pocet iteraci: "<<citac<<endl;
	cout<<"Jak jsme se trefili: "<<F<<endl;
	return funkce;
}

//psani do txt souboru
void vystup(data funkce, int pocetKroku){
	//ofstream myfile;
	//myfile.open("data.txt");
	//for(int i=0;i<=pocetKroku;i++){
		//myfile<<funkce.nezavislaPromenna[i]<<" "<<funkce.zavislaPromenna[i]<<endl;
	//}
	//myfile.close();
	FILE * pfile;
	pfile=fopen("data.txt","w");
	for(int i=0;i<=pocetKroku;i++){
		fprintf(pfile,"%f ",funkce.nezavislaPromenna[i]);
		fprintf(pfile,"%f\n",funkce.zavislaPromenna[i]);
		//cout<<funkce.nezavislaPromenna[i]<<" "<<funkce.zavislaPromenna[i]<<endl;
		//cout<<funkce.nezavislaPromenna[i]<<" "<<funkce.derivaceZavProm[i]<<endl;
	}
	fclose(pfile);
}

int main()
{
	//zadani okrajovych podminek
	double polohaA;
	double derivaceB;
	int pocetKroku;
	double presnost;
	cout << "Zadejte polohu v bodě 0: ";
	cin >> polohaA;
	cout << "Zadejte derivaci v bodě pi/2: ";
	cin >> derivaceB;
	cout << "Zadejte počet kroků: ";
	cin >> pocetKroku;
	cout << "Zadejte přesnost: ";
	cin >> presnost;
	cout << endl;
	if(pocetKroku>10000){
		cout<<"Maximální počet kroků je 10 000!"<<endl;
	}
	else{
		data funkce=metodaStrelby(polohaA,derivaceB,pocetKroku,presnost);
		vystup(funkce, pocetKroku);
		//vypisovani kontrolnich udaju
		//cout<<"Poloha v bode 0 je rovna: "<<funkce.zavislaPromenna.front()<<"\nPoloha v bode pi/2 je rovna: "<<funkce.zavislaPromenna.back()<<"\nDerivace v bode 0 je rovna: "<<funkce.derivaceZavProm.front()<<"\nDerivace v bode pi/2 je rovna: "<<funkce.derivaceZavProm.back()<<endl;
		cout<<"Poloha v bode 0 je rovna: "<<funkce.zavislaPromenna.front()<<"\nDerivace v bode 0 je rovna: "<<funkce.derivaceZavProm.front()<<"\nDerivace v bode pi/2 je rovna: "<<funkce.derivaceZavProm.back()<<endl;
	}
	return 0;
}
