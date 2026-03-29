#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int SIZE = 4; // Global variable for matrix size
int i;
int j;
int k;

class Matrix {
    private:
        int data[SIZE][SIZE]; // 2D array for matrix data (using int for simplicity)

    public:
        // 1. Read values from stdin into a matrix
        static void readFromStdin(const string& filename, Matrix& m1, Matrix& m2){
            ifstream file(filename);
            if (!file.is_open()){
                cerr<<"Failed to open file."<<filename<<endl;
                return;
            }
            //creating matrix 1
            for (i=0;i<SIZE;i++){
                for (j=0;j<SIZE;j++){
                    file >> m1.data[i][j];
                }
            }

            //Creating matrix 2
            for (i=0;i<SIZE;i++){
                for (j=0;j<SIZE;j++){
                    file >> m2.data[i][j];
                }
            }

            if (file.fail() && !file.eof()){
                cerr<<"Error reading file"<<endl;
            }
            file.close();
        }

        // 2. Display a matrix
        void display(){
            for ( i = 0; i< SIZE; i++) {
                for ( j = 0; j < SIZE; j++) {
                    std::cout << data[i][j] << " ";
                }
                std::cout << std::endl;
            }
        }

        // 3. Add two matrices (operator overloading for +)
        Matrix operator+(const Matrix& other){
            int sol[SIZE][SIZE]={};

            for (i=0;i<SIZE;i++){
                for (j=0;j<SIZE;j++){
                    sol[i][j] = data[i][j] + other.data[i][j];
                }
            }

            Matrix result;
            for (i=0;i<SIZE;i++){
                for (j=0;j<SIZE;j++){
                    result.data[i][j] = sol[i][j];
                }
            }
            return result;
        }
        
        // 4. Multiply two matrices (operator overloading for *)
        Matrix operator*(const Matrix& other){
            int sol[SIZE][SIZE]={};

            for (i=0;i < SIZE; i++){
                for (j=0; j<SIZE; j++){
                    for (k=0; k<SIZE; k++){
                        sol[i][j] += data[i][k] * other.data[k][j];
                    }
                }
            }
            Matrix result;
            for (i=0;i<SIZE;i++){
                for (j=0;j<SIZE;j++){
                    result.data[i][j] = sol[i][j];
                }  
            }            
            return result;
        }
        
        // 5. Compute the sum of matrix diagonal elements
        int sumOfDiagonals(){
            int sum = 0;
            for(i=0; i<SIZE; i++){
                sum += data[i][i];
                sum += data[i][SIZE-1-i];
            }
            return sum;
        }
        
        // 6. Swap matrix rows
        void swapRows(int row1, int row2){
            int temprow[SIZE]; /*Temp value to store current row*/
            for (i=0;i<SIZE;i++){
                temprow[i] = data[row1-1][i];
            }


            //Replace first row
            for (i=0;i<SIZE;i++){
                data[row1-1][i] = data[row2-1][i];
            }

            //Replace second row
            for (i=0;i<SIZE;i++){
                data[row2-1][i] = temprow[i];
            }
        }
        
};




int main() {
    Matrix m1,m2;
    string filePath;
    cout<<"Enter file name:";
    cin >> filePath;
    Matrix::readFromStdin(filePath, m1, m2);

    cout << "Matrix 1:"<<endl;
    m1.display();
    cout << "Matrix 2:"<<endl;
    m2.display();

    //Addition
    cout<<"Matrix 1 + Matrix 2"<<endl;
    Matrix sum = m1+m2;
    sum.display();

    //Multiplication
    cout<<"Matrix 1 * Matrix 2"<<endl;
    Matrix product = m1*m2;
    product.display();

    //Sum of diagonals
    cout<<"Sum of diagonals of m1:"<<m1.sumOfDiagonals()<<endl;

    //Swap rows
    int r1,r2;
    cout<<"Enter rows to be swapped:"<<endl;
    cin>> r1;
    cin>> r2;
    m1.swapRows(r1,r2);
    cout<<"Matrix 1 after row swap:"<<endl;
    m1.display();

    return 0;
}
