// CMSC 341 - Fall 2023 - Project 4
#include "dealer.h"
CarDB::CarDB(int size, hash_fn hash, prob_t probing = DEFPOLCY){
    m_hash = hash; 
    m_newPolicy = probing; 
    m_currentSize = 0; 
    m_oldSize = 0;
    m_currNumDeleted = 0; 
    m_oldNumDeleted = 0;
    m_currProbing = probing;
    m_oldProbing = DEFPOLCY;
    m_oldTable = nullptr;
    if(isPrime(size)){
        m_currentCap = size;
    }
    else{ 
        m_currentCap = findNextPrime(size);
    }

    m_currentTable = new Car[m_currentCap];

    for(int i = 0; i < m_currentCap; i++){
        m_currentTable[i] = EMPTY;
    }
}

CarDB::~CarDB(){
    delete[] m_currentTable;
    delete[] m_oldTable;
}

void CarDB::changeProbPolicy(prob_t policy){
    m_newPolicy = policy;
}

bool CarDB::insert(Car car){
    //check if car has valid ID
    if(car.getDealer() < MINID or car.getDealer() > MAXID){
        return false;
    }

    // Check if car is already in the table
    if(getCar(car.getModel(), car.getDealer()).getUsed()){
        return false;
    }
    //sets index based on hash function
    int index = m_hash(car.getModel()) % m_currentCap;
    int startIndex = index;

    for (int i = 0; i < m_currentCap; i++){
        // Check if the current index is empty or deleted
        if(!m_currentTable[index].getUsed()){
            //if empty increases size else just replacing deleted bucket
            if(m_currentTable[index] == EMPTY){
                m_currentSize++;
            }
            // Insert the Car object into the current index
            car.setUsed(true);
            m_currentTable[index] = car;

            //if oldtable is not a null ptr, it exists and is in the middle of transfering data
            if(m_oldTable){
                // Transfer 25% of data
                for(int j = 0; j < (m_oldSize / 4); j++){
                    int x = 0;
                    //skip over empty buckets
                    while(m_oldTable[x] == EMPTY){
                        x++;
                    }
                    //if all data transfered
                    if(x == m_oldSize){
                        delete[] m_oldTable;
                        m_oldTable = nullptr;
                        return true;
                    }
                    else{
                        m_currentTable[x] = m_oldTable[x];
                        m_currentSize++;
                        m_oldTable[x] = EMPTY;
                    }
                }
            }
            //check rehash criteria
            else if(lambda() > 0.5){
                // if not currently incrementally rehashing then create new hash table
                int newCap = findNextPrime((m_currentSize - m_currNumDeleted)*4);
                Car* newTable = new Car[newCap];
                int newSize = 0;

                for(int j = 0; j < newCap; j++){
                    newTable[j] = EMPTY;
                }

                // Transfer 25% of data
                for(int j = 0; j < (m_currentSize / 4); j++){
                    int x = 0;
                    while(m_currentTable[x] == EMPTY){
                        x++;
                    }
                    newTable[x] = m_currentTable[x];
                    m_currentTable[x] = EMPTY;
                    newSize++;
                    x++;
                }

                // Remove the old table and update variables
                m_oldTable = m_currentTable;
                m_oldSize = m_currentSize;
                m_oldNumDeleted = m_currNumDeleted;
                m_oldProbing = m_currProbing;
                m_oldCap = m_currentCap;
                m_currentTable = newTable;
                m_currentCap = newCap;
                m_currProbing = m_newPolicy;

            }

            return true;
        }

        // collision handling
        if(m_currProbing == QUADRATIC){
            index = (startIndex + (i * i)) % m_currentCap;
        } 
        else if(m_currProbing == DOUBLEHASH){
            index = (startIndex + (i * (11 - (startIndex % 11)))) % m_currentCap;
        }
    }

    return false;
}

bool CarDB::remove(Car car){
    //sets index based on hash function
    int index = m_hash(car.getModel()) % m_currentCap;
    int startIndex = index;

    for(int i = 0; i < m_currentSize; i++){
        // Check if the current index is correct car
        if(m_currentTable[index].m_used and (m_currentTable[index] == car)){
            m_currentTable[index].setUsed(false);
            m_currNumDeleted++;
            return true;
        
            // Check if oldtable exist meaning transfer is still going

            if(m_oldTable){
                // Transfer 25% of data
                for(int j = 0; j < (m_oldSize / 4); j++){
                    int x = 0;
                    //skip over empty buckets
                    while(m_oldTable[x] == EMPTY){
                        x++;
                    }
                    //if all data transfered
                    if(x == m_oldSize){
                        delete[] m_oldTable;
                        m_oldTable = nullptr;
                        return true;
                    }
                    else{                                
                        m_currentTable[x] = m_oldTable[x];
                        m_currentSize++;
                        m_oldTable[x] = EMPTY;
                    }
                }
                return true;
            }
            //check rehash criteria
            else if(deletedRatio() > 0.8){
                // if not currently incrementally rehashing then create new hash table
                int newCap = findNextPrime((m_currentSize - m_currNumDeleted)*4);
                Car* newTable = new Car[newCap];
                int newSize = 0;

                for(int j = 0; j < newCap; j++){
                    newTable[j] = EMPTY;
                }

                // Transfer 25% of data
                for(int j = 0; j < (m_currentSize / 4); j++){
                    int x = 0;
                    while(m_currentTable[x] == EMPTY){
                        x++;
                    }
                    newTable[x] = m_currentTable[x];
                    m_currentTable[x] = EMPTY;
                    newSize++;
                    x++;
                }

                // Remove the old table and update variables
                m_oldTable = m_currentTable;
                m_oldSize = m_currentSize;
                m_oldNumDeleted = m_currNumDeleted;
                m_oldProbing = m_currProbing;
                m_oldCap = m_currentCap;
                m_currentTable = newTable;
                m_currentCap = newCap;
                m_currProbing = m_newPolicy;
                return true;
            }  
            return true;

        }

        if(m_currentTable[index] == car){
            return true;
        }

        //collision handling
        if(m_currProbing == QUADRATIC){
            index = (startIndex + (i * i)) % m_currentCap;
        } 
        else if(m_currProbing == DOUBLEHASH){
            index = (startIndex + (i * (11 - (startIndex % 11)))) % m_currentCap;
        }

    }

    if(m_oldTable){
        for(int i = 0; i < m_oldSize; i++){
            // Check if car is at current index
            if(m_oldTable[index].getUsed() and m_oldTable[index] == car){
                m_oldTable[index].setUsed(false);
                m_oldNumDeleted++;

                for(int j = 0; j < (m_oldSize / 4); j++){
                    int x = 0;
                    //skip over empty buckets
                    while(m_oldTable[x] == EMPTY){
                        x++;
                    }
                    //if all data transfered
                    if(x == m_oldSize){
                        delete[] m_oldTable;
                        m_oldTable = nullptr;
                        return true;
                    }
                    else{                                
                        m_currentTable[x] = m_oldTable[x];
                        m_currentSize++;
                        m_oldTable[x] = EMPTY;
                    }
                }
                return true;
            }

            // collision handling to find next index
            if(m_oldProbing == QUADRATIC){
            index = (startIndex + (i * i)) % m_currentCap;
            } 
            else if(m_oldProbing == DOUBLEHASH){
                index = (startIndex + (i * (11 - (startIndex % 11)))) % m_currentCap;
            }
        }
    }

    cout << "why" << endl;
    return false;



}

Car CarDB::getCar(string model, int dealer) const{
    int index = m_hash(model) % m_currentCap;
    int startIndex = index;

    // Search in the current table
    for(int i = 0; i < m_currentSize; i++){
        // Check if car is at current index and not deleted
        if(m_currentTable[index].getModel() == model and m_currentTable[index].getDealer() == dealer and m_currentTable[index].getUsed()){
            return m_currentTable[index]; 
        }

        // collision handling to find next index
        if(m_currProbing == QUADRATIC){
            index = (startIndex + (i * i)) % m_currentCap;
        } 
        else if(m_currProbing == DOUBLEHASH){
            index = (startIndex + (i * (11 - (startIndex % 11)))) % m_currentCap;
        }
    }

    // Search in the old table
    if(m_oldTable){
        for(int i = 0; i < m_oldSize; i++){
            // Check if car is at current index and not deleted
            if(m_oldTable[index].getModel() == model and m_oldTable[index].getDealer() == dealer and m_oldTable[index].getUsed()){
                return m_oldTable[index]; // Car object found in the old table
            }

            // collision handling to find next index
            if(m_oldProbing == QUADRATIC){
            index = (startIndex + (i * i)) % m_currentCap;
            } 
            else if(m_oldProbing == DOUBLEHASH){
                index = (startIndex + (i * (11 - (startIndex % 11)))) % m_currentCap;
            }
        }
    }

    return EMPTY;
}

float CarDB::lambda() const {
      return float(m_currentSize)/m_currentCap;
}

float CarDB::deletedRatio() const {
    return float(m_currentSize - m_currNumDeleted)/m_currNumDeleted;
}

void CarDB::dump() const {
    cout << "Dump for the current table: " << endl;
    if (m_currentTable != nullptr)
        for (int i = 0; i < m_currentCap; i++) {
            cout << "[" << i << "] : " << m_currentTable[i] << endl;
        }
    cout << "Dump for the old table: " << endl;
    if (m_oldTable != nullptr)
        for (int i = 0; i < m_oldCap; i++) {
            cout << "[" << i << "] : " << m_oldTable[i] << endl;
        }
}

bool CarDB::updateQuantity(Car car, int quantity){
    int index = m_hash(car.getModel()) % m_currentCap;
    int startIndex = index;

    // Search in the current table
    for(int i = 0; i < m_currentSize; i++){
        // Check if car is at current index and not deleted
        if(m_currentTable[index].getUsed() and car == m_currentTable[index]){
            m_currentTable[index].setQuantity(quantity);; 
            return true;
        }

        // collision handling to find next index
        if(m_currProbing == QUADRATIC){
            index = (startIndex + (i * i)) % m_currentCap;
        } 
        else if(m_currProbing == DOUBLEHASH){
            index = (startIndex + (i * (11 - (startIndex % 11)))) % m_currentCap;
        }
    }

    // Search in the old table
    if(m_oldTable){
        for(int i = 0; i < m_oldSize; i++){
            // Check if car is at current index and not deleted
            if(m_oldTable[index].getUsed() and m_oldTable[index] == car){
                m_oldTable[index].setQuantity(quantity);; 
                return true;
            }

            // collision handling to find next index
            if(m_oldProbing == QUADRATIC){
            index = (startIndex + (i * i)) % m_currentCap;
            } 
            else if(m_oldProbing == DOUBLEHASH){
                index = (startIndex + (i * (11 - (startIndex % 11)))) % m_currentCap;
            }
        }
    }

    return false;
}

bool CarDB::isPrime(int number){
    bool result = true;
    for (int i = 2; i <= number / 2; ++i) {
        if (number % i == 0) {
            result = false;
            break;
        }
    }
    return result;
}

int CarDB::findNextPrime(int current){
    //we always stay within the range [MINPRIME-MAXPRIME]
    //the smallest prime starts at MINPRIME
    if (current < MINPRIME) current = MINPRIME-1;
    for (int i=current; i<MAXPRIME; i++) { 
        for (int j=2; j*j<=i; j++) {
            if (i % j == 0) 
                break;
            else if (j+1 > sqrt(i) and i != current) {
                return i;
            }
        }
    }
    //if a user tries to go over MAXPRIME
    return MAXPRIME;
}

ostream& operator<<(ostream& sout, const Car &car ) {
    if (!car.m_model.empty())
        sout << car.m_model << " (" << car.m_dealer << "," << car.m_quantity<< ")";
    else
        sout << "";
  return sout;
}

bool operator==(const Car& lhs, const Car& rhs){
    // since the uniqueness of an object is defined by model and delaer
    // the equality operator considers only those two criteria
    return ((lhs.m_model == rhs.m_model) && (lhs.m_dealer == rhs.m_dealer));
}