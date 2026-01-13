#include <sm/PIDreg.hpp>
#include <iostream>


double sym_value = 0.0; //symulate value from mesurment
double set_value = 10.0; //value witch we want mesure in output
double dt = 0.1; //time step
int iteration = 100; //number of iteration


int main(){
    sm::PIDreg<double> PID1(1.2, 0.4, 0.1, 10.0); //Construct PID

    std::cout<<"PID1 object was create"<<std::endl;

    for(int i = 0; i < iteration; i++){
        PID1.update(sym_value, dt); //update value
        sym_value += PID1.getLastValue() * dt - 0.1; //last value getter use with symulte intere and stady decline

        std::cout<<"Actual value: "<<sym_value<<"; "<<"Actual error: "<<PID1.getLastError()<<"; "<<
        "Actual time: "<<dt*i<<std::endl;
    }
    //test is limits?
    if(PID1.getIsLimits()){
        std::cout<<"Limits enable"<<std::endl;
    }else{
        std::cout<<"Limits disable"<<std::endl;
    }

    //turn off differential component
    if(PID1.turnOFF_D()){
        std::cout<<"Differential component was disable"<<std::endl;
    }

    //turn off differential component
    if(PID1.turnOFF_I()){
        std::cout<<"Integer component is disabling"<<std::endl;
    }

    //change value to make exersisie for P component harder
    sym_value = 5.0;

    std::cout<<"Now only Proportional component working"<<std::endl;
    std::cout<<"Now we strat from: "<<sym_value<<std::endl;
    std::cout<<"We must increse amplifire of P"<<std::endl;

    PID1.changeP(3.0); //incrasing Proportional component

    std::cout<<"Now Proportional component has: "<<PID1.getPcoefficient()<<"amplifire"<<std::endl;

    for(int i = 0; i < iteration; i++){
        
        sym_value += PID1.update(sym_value, dt) * dt - 0.1; //other metode to get value in one step

        std::cout<<"Actual value: "<<sym_value<<"; "<<"Actual error: "<<PID1.getLastError()<<"; "<<
        "Actual time: "<<dt*i<<std::endl;
    }

    std::cout<<"Now we can see that 'I' was schading and error increse"<<std::endl;
}