#include "dealer.h"
#include <random>
#include <vector>
#include <algorithm>
enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL, SHUFFLE};
class Random {
public:
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = std::normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min,max);
        }
        else if (type == UNIFORMREAL) { //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min,(double)max);
        }
        else { //the case of SHUFFLE to generate every number only once
            m_generator = std::mt19937(m_device());
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }

    void getShuffle(vector<int> & array){
        // the user program creates the vector param and passes here
        // here we populate the vector using m_min and m_max
        for (int i = m_min; i<=m_max; i++){
            array.push_back(i);
        }
        shuffle(array.begin(),array.end(),m_generator);
    }

    void getShuffle(int array[]){
        // the param array must be of the size (m_max-m_min+1)
        // the user program creates the array and pass it here
        vector<int> temp;
        for (int i = m_min; i<=m_max; i++){
            temp.push_back(i);
        }
        std::shuffle(temp.begin(), temp.end(), m_generator);
        vector<int>::iterator it;
        int i = 0;
        for (it=temp.begin(); it != temp.end(); it++){
            array[i] = *it;
            i++;
        }
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result*100.0)/100.0;
        return result;
    }
    
    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution

};
unsigned int hashCode(const string str) {
   unsigned int val = 0 ;
   const unsigned int thirtyThree = 33 ;  // magic number from textbook
   for (unsigned int i = 0 ; i < str.length(); i++)
      val = val * thirtyThree + str[i] ;
   return val ;
}

class Tester{
    public:
    bool insertHash(vector<Car> data){
        cout << endl << endl << "Following is the test message for testing the CarDB class's insert function:\n" << endl;

        CarDB test(MINPRIME, hashCode, DOUBLEHASH);
        for (vector<Car>::iterator it = data.begin(); it != data.end(); it++){
            if (!test.insert(*it)){
                return false;
            }
            int index = hashCode(it -> getModel())% test.m_currentCap ;
            if(!(test.m_currentTable[index] == *it)){
               return false;
            }
        }
        if(test.m_currentSize != 5){
            cout << "bad size" << endl;
            return false;
        }
        return true;

    }

    bool getCarError(vector<Car> data){
        cout << endl << endl << "Following is the test message for testing the CarDB class's getCar function(Error case):\n" << endl;
        
        CarDB test(MINPRIME, hashCode, DOUBLEHASH);
        for (vector<Car>::iterator it = data.begin(); it != data.end(); it++){
            if (!test.insert(*it)){
                return false;
            }
        }

        Car fake("Toyota", 3, 1111, true);
        if((test.getCar(fake.getModel(), fake.getDealer())) == EMPTY){
            return true;
        }
        return false;
    }

    bool getCarNonCollide(vector<Car> data, Car find){
        cout << endl << endl << "Following is the test message for testing the CarDB class's getCar function(Non collide):\n" << endl;
        
        CarDB test(MINPRIME, hashCode, DOUBLEHASH);
        for (vector<Car>::iterator it = data.begin(); it != data.end(); it++){
            if (!test.insert(*it)){
                return false;
            }
        }

        if((test.getCar(find.getModel(), find.getDealer())) == find){
            return true;
        }
        return false;
    }

    bool getCarCollide(vector<Car> data, Car find){
        cout << endl << endl << "Following is the test message for testing the CarDB class's getCar function(Collide):\n" << endl;

        CarDB test(MINPRIME, hashCode, DOUBLEHASH);
        for (vector<Car>::iterator it = data.begin(); it != data.end(); it++){
            if (!test.insert(*it)){
                return false;
            }
        }

        if((test.getCar(find.getModel(), find.getDealer())) == find){
            return true;
        }
        return false;
        
    }

    bool removeNonCollide(vector<Car> data){
        cout << endl << endl << "Following is the test message for testing the CarDB class's remove function(Non collide):\n" << endl;
        
        CarDB test(MINPRIME, hashCode, DOUBLEHASH);
        for (vector<Car>::iterator it = data.begin(); it != data.end(); it++){
            if (!test.insert(*it)){
                return false;
            }
        }

        unsigned int limit = 0; 
        for (vector<Car>::iterator it = data.begin(); it != data.end(); it++){
            while(limit < data.size()){
                if (!(test.remove(*it))){
                    return false;
                }
                limit++;
            }
        }
        return true;

    }


    bool removeCollide(vector<Car> data){
        cout << endl << endl << "Following is the test message for testing the CarDB class's remove function(Collide):\n" << endl;
        
        CarDB test(MINPRIME, hashCode, DOUBLEHASH);
        for (vector<Car>::iterator it = data.begin(); it != data.end(); it++){
            if (!test.insert(*it)){
                return false;
            }
        }
        unsigned int limit = 0; 
        for (vector<Car>::iterator it = data.begin(); it != data.end(); it++){
            while(limit < data.size()){
                if (!test.remove(*it)){
                    return false;
                }
                limit++;
            }
        }
        return true;        

    }
    
};

string carModels[5] = {"challenger", "stratos", "gt500", "miura", "x101"};
string dealers[5] = {"super car", "mega car", "car world", "car joint", "shack of cars"};

int main(){
    Tester tester;
    vector<Car> dataList;
    vector<Car> dataCollide;
    vector<Car> dataRehash;
    Random RndID(MINID,MAXID);
    Random RndCar(0,4);// selects one from the carModels array
    Random RndQuantity(0,50);
    Car getTest;
    Car getTest2;

    for (int i=0;i<5;i++){
        // generating non colliding data
        Car dataObj = Car(carModels[i], RndQuantity.getRandNum(), 
                          RndID.getRandNum(), true);
        // saving data for later use
        dataList.push_back(dataObj);
        if(i == 3){
            getTest = dataObj;
        }
    }

    for (int j=0;j<49;j++){
        // generating random data
        Car dataObj = Car(carModels[RndCar.getRandNum()], RndQuantity.getRandNum(), 
                          RndID.getRandNum(), true);
        // saving data for later use
        dataCollide.push_back(dataObj);
        if(j == 26){
            getTest2 = dataObj;
        }
    }

    for (int j=0;j<100;j++){
        // generating random data
        Car dataObj = Car(carModels[RndCar.getRandNum()], RndQuantity.getRandNum(), 
                          RndID.getRandNum(), true);
        // saving data for later use
        dataRehash.push_back(dataObj);
    }
    

    if(tester.insertHash(dataList)){
        cout << "Test msg: CarDB insert function test passed!\n" << endl;
    }
    else{
        cout << "Test msg: CarDB insert function test failed!\n" << endl;
    }

    if(tester.getCarError(dataList)){
        cout << "Test msg: CarDB getCar function test (Error case) passed!\n" << endl;
    }
    else{
        cout << "Test msg: CarDB getCar function test (Error case) failed!\n" << endl;
    }

    if(tester.getCarNonCollide(dataList, getTest)){
        cout << "Test msg: CarDB getCar function test (Non collide) passed!\n" << endl;
    }
    else{
        cout << "Test msg: CarDB getCar function test (Non collide) failed!\n" << endl;
    }

    if(tester.getCarCollide(dataCollide, getTest2)){
        cout << "Test msg: CarDB getCar function test (Collide) passed!\n" << endl;
    }
    else{
        cout << "Test msg: CarDB getCar function test (Collide) failed!\n" << endl;
    }

    if(tester.removeNonCollide(dataList)){
        cout << "Test msg: CarDB remove function test (Non collide) passed!\n" << endl;
    }
    else{
        cout << "Test msg: CarDB remove function test (Non collide) failed!\n" << endl;
    }

    if(tester.removeCollide(dataCollide)){
        cout << "Test msg: CarDB remove function test (Collide) passed!\n" << endl;
    }
    else{
        cout << "Test msg: CarDB remove function test (Collide) failed!\n" << endl;
    } 


    return 0;
}