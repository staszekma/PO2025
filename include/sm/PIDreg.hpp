/**
 * @file PIDreg.hpp
 * @author Stanislaw Mazurski (smazurski@student.agh.edu.pl)
 * @brief Main interface of PID regulator
 * @version 1.0
 * @date 2026-01-13
 * 
 * @copyright Copyright (c) 2026 Stanislaw (421527). Project carried out as part of the Object-Oriented Programming course.
 * 
 */

#pragma once

#include "P_component.hpp"
#include "I_component.hpp"
#include "D_component.hpp"
#include <cmath>



namespace sm{
    /**
     * @brief   Uniwersal PID regulator witch dynamic components P, I and D
     * *All components w can turn on or off anytime when PID working.
     * 
     * @tparam T Typ can be all numeric type (ex int, float...)
     */
    template <typename T>
    class PIDreg{
        private:
        T m_setpoint; ///< setpoint value
        Component<T> *m_P = nullptr; ///< pointer to Proporcional component (Pro)
        Component<T> *m_I = nullptr; ///< pointer to Integral component (Int)
        Component<T> *m_D = nullptr; ///< pointer to Differential component (Div)
        T m_last_value = 0; ///< value of step response upadte every time when the update() function will be called
        bool m_limits = 0; ///< flag to limit step respons regulator
        T m_Hlimit = 0; ///< value of high limit step response 
        T m_Llimit = 0; ///< value of low limit step response 
        T m_last_error = 0; ///< value of last error upadte every time when the update() function will be called
        bool m_deleteI = 0; ///< flag to turn off Integral procedure
        
        public:
        
        /**
         * @brief Default construct a new PIDreg object
         * It only set setpoint to 0, limits are dispabled, all components are disabled 
         */

        PIDreg(){
            m_setpoint = 0;
        }
        
        /**
         * @brief Param construct a new PIDreg object
         * *setpoint and k_p must be choosen
         * *this constructor turns on P component,
         * *limits can be turn on only in this moment.
         * *high limit must be greater than Lowlimit and setpoint must be between Llim nad Hlim
         * *if limits turn off Hlim and Llim don't matter
         * 
         * @param K_p amplification of Proporcional component
         * @param setpoint value of set point
         * @param limits turn on/off limits (default off)
         * @param Hlim value of high limit step response (default 100)
         * @param Llim value of low limit step response (default -100)
         */

        PIDreg(T K_p, T setpoint, bool limits = 0, T Hlim = 100, T Llim = -100){
            m_P = new Pro<T>(K_p);
            m_setpoint = setpoint;
            if (limits){
                
                if (Hlim > Llim){
                    if(setpoint>=Llim){
                        m_Llimit=Llim;
                    }else{
                        m_Llimit=setpoint;
                    }
                    if(setpoint<=Hlim){
                        m_Hlimit=Hlim;
                    }else{
                        m_Hlimit=setpoint;
                    }
                    m_limits = 1;
                }
            }
        }

        /**
         * @brief Param construct a new PIDreg object
         * *setpoint, k_p and k_i must be choosen
         * *this constructor turns on P and I component,
         * *limits can be turn on only in this moment.
         * *high limit must be greater than Lowlimit and setpoint must be between Llim nad Hlim
         * *if limits turn off Hlim and Llim don't matter
         * 
         * @param K_p amplification of Proporcional component
         * @param K_i amplification of Integral component
         * @param setpoint value of set point
         * @param limits turn on/off limits (default off)
         * @param Hlim value of high limit step response (default 100)
         * @param Llim value of low limit step response (default -100)
         */

        PIDreg(T K_p, T K_i, T setpoint, bool limits = 0, T Hlim = 100, T Llim = -100){
            m_P = new Pro<T>(K_p);
            m_I = new Int<T>(K_i);
            m_setpoint = setpoint;
            if (limits){
                if (Hlim > Llim){
                    if(setpoint>=Llim){
                        m_Llimit=Llim;
                    }else{
                        m_Llimit=setpoint;
                    }
                    if(setpoint<=Hlim){
                        m_Hlimit=Hlim;
                    }else{
                        m_Hlimit=setpoint;
                    }
                    m_limits = 1;
                }
            }            
        }

        /**
         * @brief Param construct a new PIDreg object
         * *setpoint, k_p, k_i and k_p must be choosen
         * *this constructor turns on P, I and D component,
         * *limits can be turn on only in this moment.
         * *high limit must be greater than Lowlimit and setpoint must be between Llim nad Hlim
         * *if limits turn off Hlim and Llim don't matter
         * 
         * @param K_p amplification of Proporcional component
         * @param K_i amplification of Integral component
         * @param K_d amplification of Differential component
         * @param setpoint value of set point
         * @param limits turn on/off limits (default off)
         * @param Hlim value of high limit step response (default 100)
         * @param Llim value of low limit step response (default -100)
         */

        PIDreg(T K_p, T K_i, T K_d, T setpoint, bool limits = 0, T Hlim = 100, T Llim = -100){
            m_P = new Pro<T>(K_p);
            m_I = new Int<T>(K_i);
            m_D = new Div<T>(K_d);
            m_setpoint = setpoint;
            if (limits){
                
                if (Hlim > Llim){
                    if(setpoint>=Llim){
                        m_Llimit=Llim;
                    }else{
                        m_Llimit=setpoint;
                    }
                    if(setpoint<=Hlim){
                        m_Hlimit=Hlim;
                    }else{
                        m_Hlimit=setpoint;
                    }
                    m_limits = 1;
                }
            }            
        }
        
        /**
         * @brief update() calculate and return m_last_value
         * *if limits turn on chcek Hlim and Llim and if its nesssesary matches m_last_value
         * 
         * @param value real output value mesured in call update() moment 
         * @param dt time from last call update()
         * *must be grater than 0 
         * @return T calculated value
         * @return 0 in error case
         */

        T update(const T& value, const T& dt=1){
            if (dt==0){
                return m_last_value;
            }
            if (dt<0){
                return 0;
            }
            m_last_error = m_setpoint - value;
            m_last_value = 0;
            if (m_P){
                m_last_value += m_P->calculate(m_last_error);
            }
            if (m_I){
                m_last_value += m_I->calculate(m_last_error, dt);
                if (m_deleteI){
                    if(std::abs(m_I->getval())<std::abs(m_last_value)*0.01){
                        delete m_I;
                        m_I = nullptr;
                    }
                }
            }
            if (m_D){
                m_last_value += m_D->calculate(m_last_error, dt);
            }
            if(m_limits){
                m_last_value = std::min(m_Hlimit,
                                std::max(m_last_value, m_Llimit));
                
            }
            return m_last_value;
        }

        /**
         * @brief Turn on Proporcional component
         * 
         * @param K_p amplification of Proporcional component
         * @return true if Proporcional component is turned on and K_p value is set
         * @return false if something goes wrong (ex. Proporcional component doesn't exist after call this function)
         */

        bool turnON_P(T K_p=1){
            if (m_P){
                return setP(K_p);
            }else{
                m_P = new Pro<T>(K_p);
                return m_P != nullptr;
            }
        }

        /**
         * @brief Turn on Integral component
         * 
         * @param K_p amplification of Integral component
         * @return true if Integral component is turned on and K_i value is set
         * @return false if something goes wrong (ex. Integral component doesn't exist after call this function)
         */

        bool turnON_I(T K_i=1){
            if (m_I){
                m_I->activeDelete(0);
                m_deleteI = 0;
                return setI(K_i);
            }else{
                m_I = new Int<T>(K_i);
                return m_I != nullptr;
            }
        }

        /**
         * @brief Turn on Differential component
         * 
         * @param K_p amplification of Differential component
         * @return true if Differential component is turned on and K_d value is set
         * @return false if something goes wrong (ex. Differential component doesn't exist after call this function)
         */

        bool turnON_D(T K_d=1){
            if (m_D){
                return setD(K_d);
            }else{
                m_D = new Div<T>(K_d);
                return m_D != nullptr;
            }
        }

        /**
         * @brief Turn off Proporcional component
         * 
         * @return true if Proporcional component deleted
         * @return false if Proporcional component doesn't exist before call function
         */

        bool turnOFF_P(){
            if (m_P){
                delete m_P;
                m_P = nullptr;
                return m_P == nullptr;
            }else{
                return 0;
            }
        }

        /**
         * @brief Turn off Integral component
         * 
         * @return true if Integral component deleted
         * @return false if Integral component doesn't exist before call function
         */

        bool turnOFF_I(){
            if (m_I){
                m_I->activeDelete(1);
                m_deleteI = 1;
                return m_deleteI;
            }else{
                return 0;
            }
        }

        /**
         * @brief Turn off Differential component
         * 
         * @return true if Differential component deleted
         * @return false if Differential component doesn't exist before call function
         */

        bool turnOFF_D(){
            if (m_D){
                delete m_D;
                m_D = nullptr;
                return (m_D == nullptr);
            }else{
                return 0;
            }
        }

        /**
         * @brief Get the Last Value of step response
         * 
         * @return T last value of step response
         */

        T getLastValue() const{
            return m_last_value;
        }

        /**
         * @brief Get the Last Error value
         * 
         * @return T last value of error
         */

        T getLastError() const{
            return m_last_error;
        }

        /**
         * @brief Get the Setpoint value
         * 
         * @return T value of setpoint
         */

        T getSetpoint() const{
            return m_setpoint;
        }

        /**
         * @brief Get the Proporcional coefficient
         * 
         * @return T value of Proporcional coefficient
         * @return 0 if Proporcional component doesn't exist
         */

        T getPcoefficient() const{
            if(m_P != nullptr){
                return m_P->getK();
            }else{
                return 0;
            }
        }

        /**
         * @brief Get the Integral coefficient
         * 
         * @return T value of Integral coefficient
         * @return 0 if Integral component doesn't exist
         */

        T getIcoefficient() const{
            if(m_I != nullptr){
                return m_I->getK();
            }else{
                return 0;
            }
        }

        /**
         * @brief Get the Differential coefficient
         * 
         * @return T value of Differential coefficient
         * @return 0 if Differential component doesn't exist
         */

        T getDcoefficient() const{
            if(m_D != nullptr){
                return m_D->getK();
            }else{
                return 0;
            }
        }

        /**
         * @brief Get the High Limit
         * 
         * @return T High limit value
         * @return 0 if limits turn off
         */

        T getHighLimit() const{
            if(m_limits){
                return m_Hlimit;
            }else{
                return 0;
            }
        }

        /**
         * @brief Get the Low Limit
         * 
         * @return T Low limit value
         * @return 0 if limits turn off 
         */

        T getLowLimit() const{
            if(m_limits){
                return m_Llimit;
            }else{
                return 0;
            }
        }

        /**
         * @brief Get the info about Limits flag
         * 
         * @return true
         * @return false 
         */

        bool getIsLimits() const{
            return m_limits;
        }

        /**
         * @brief Set the setpoint
         * 
         * @param value value of setpoint
         * @return true if setpoint sucessful changed
         * @return false if setpoint doesn't changed
         */
        
        bool setPoint(T value){
            if(m_limits){
                if((m_Hlimit>=value)&&(value>=m_Llimit)){
                    m_setpoint = value;
                    return 1;
                }else{
                    return 0;
                }
            }else{
                m_setpoint = value;
                return 1;
            }
        }
        
        /**
         * @brief Set the amplification of Proporcional component
         * 
         * @param K_p amplification of Proporcional component
         * @return true if value sucessful changed
         * @return false if Proporcional component doesn't exsist
         */

        bool setP(T K_p){
            if (m_P != nullptr){
                return m_P->setK(K_p);
            }else{
                return 0;
            }
        }

        /**
         * @brief Set the amplification of Integral component
         * 
         * @param K_p amplification of Integral component
         * @return true if value sucessful changed
         * @return false if Integral component doesn't exsist
         */
        
        bool setI(T K_i){
            if (m_I != nullptr){
                return m_I->setK(K_i);
            }else{
                return 0;
            }
        }

        /**
         * @brief Set the amplification of Differential component
         * 
         * @param K_p amplification of Differential component
         * @return true if value sucessful changed
         * @return false if Differential component doesn't exsist
         */
        
        bool setD(T K_d){
            if (m_D != nullptr){
                return m_D->setK(K_d);
            }else{
                return 0;
            }
        }

        /**
         * @brief Set the Low Limit
         * 
         * @param low_limit new value of lowlimit
         * @return true if low limit was changed
         * @return false if limits are disabled
         */

        bool setLowLimit(T low_limit){
            if (m_limits){
                if ((low_limit<m_Hlimit)&&(low_limit<=m_setpoint)){
                    m_Llimit=low_limit;
                    return 1;
                }else{
                    return 0;
                }
            }else{
                return 0;
            }
        }

        /**
         * @brief Set the High Limit
         * 
         * @param high_limit new value of highlimit
         * @return true if high limit was changed
         * @return false if limits are disabled
         */

        bool setHighLimit(T high_limit){
            if (m_limits){
                if ((high_limit>m_Llimit)&&(high_limit>=m_setpoint)){
                    m_Hlimit=high_limit;
                    return 1;
                }else{
                    return 0;
                }
            }else{
                return 0;
            }
        }

        /**
         * @brief increse the apllification of Proporcional coefficient value by "change_value"
         * 
         * @param change_value value of increse
         * @return true if value changed sucessful
         * @return false if Proporcional component doesn't exist
         */

        bool changeP(T change_value){
            if(m_P){
                *m_P += change_value;
                return 1;
            }else{
                return 0;
            }
        }

        /**
         * @brief increse the apllification of Intergal coefficient value by "change_value"
         * 
         * @param change_value value of increse
         * @return true if value changed sucessful
         * @return false if Integral component doesn't exist
         */

        bool changeI(T change_value){
            if(m_I){
                *m_I += change_value;
                return 1;
            }else{
                return 0;
            }
        }

        /**
         * @brief increse the apllification of Differential coefficient value by "change_value"
         * 
         * @param change_value value of increse
         * @return true if value changed sucessful
         * @return false if Differential component doesn't exist
         */

        bool changeD(T change_value){
            if(m_D){
                *m_D += change_value;
                return 1;
            }else{
                return 0;
            }
        }

        /**
         * @brief increse the Low limit value by "change_value"
         * 
         * @param change_value value of increse
         * @return true if value changed sucessful
         * @return false if
         * *limits turn off or,
         * *actual low limit + change_value > high limit or
         * *actual low limit + change_value > setpoint
         */

        bool changeLowLimit(T change_value){
            if (m_limits){
                if ((m_Llimit+change_value<m_Hlimit)&&(m_Llimit+change_value<=m_setpoint)){
                    m_Llimit+=change_value;
                    return 1;
                }else{
                    return 0;
                }
            }else{
                return 0;
            }
        }

        /**
         * @brief increse the high limit value by "change_value"
         * 
         * @param change_value value of increse
         * @return true if value changed sucessful
         * @return false if
         * *limits turn off or,
         * *actual high limit + change_value < low limit or
         * *actual high limit + change_value < setpoint
         */

        bool changeHighLimit(T change_value){
            if (m_limits){
                if ((m_Hlimit+change_value>m_Llimit)&&(m_Hlimit+change_value>=m_setpoint)){
                    m_Hlimit+=change_value;
                    return 1;
                }else{
                    return 0;
                }
            }else{
                return 0;
            }
        }

        /**
         * @brief Destroy the PIDreg object
         * 
         */

        ~PIDreg(){
            delete m_P;
            delete m_I;
            delete m_D;
        }
    };
}