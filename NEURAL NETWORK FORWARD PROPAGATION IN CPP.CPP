/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <vector>
#include <cmath>
#include <random>
using namespace std;

//5%  error
#define double long double
    double b=0.0;//
    int no_of_input=10;
    vector<double>w(no_of_input,10.0);//w-->weights
   int epochs=2e4;int gap=200;
   double learning_rate=10;
   
   /* NEURAL NETWORK ARCHITECHCURE-->
   goal--> classifiying 10 (0,1,2..8,9) handwrtten digits by neural network
   
    INPUT LAYER--> 10 NEURONS (10 digits' images are inputs)
    1ST HIDDEN LAYOR-->7 NEURONS
   2ND HIDDEN LAYOR--> 5 HIDDEN NEURONS
   OUTPUT LAYOR--> 10 (NUERON)-->PROBABILITIES
   */
   
   
   
   
   /*
   activation layor->
   */
vector<vector<double>> Relu(vector<vector<double>>&z){
     int n=z.size(),m=z[0].size();
     for(auto &it:z){
         for(auto &ii:it){
             if(ii<=0.0)ii=0.0;
         }//ii=max(0f,ii);
     }
     return z;
     
 }
 double sigmoid(double z){
     return 1.0/(1+exp(-z));//
 }
 
 
 /*
 MATRIX OPERATION SECTION-->
 */
vector<vector<double>> matrix_add(const vector<vector<double>>&mult,const vector<vector<double>>&bias
 ){
     //mult-->n*p
     //bias-->n*p
     int n=mult.size();int p=mult[0].size();
     vector<vector<double>>ans(n,vector<double>(p,0.0));
     for(int i=0;i<n;i++){
         for(int j=0;j<p;j++) ans[i][j]=mult[i][j]+bias[i][j];
     }
     //
     return ans;
     
 }
 //multiplaiction
vector<vector<double>>  matrix_mult(vector<vector<double>>a,vector<vector<double>>b
){
     //a-->n*m
     //b-->m*p
     //mult==a*b-->n*p
   
    int n=a.size(),m=a[0].size(),p=b[0].size();
      vector<vector<double>>mult(n,vector<double>(p,0.0));
    for(int i=0;i<n;i++){
        for(int j=0;j<p;j++){
            
            for(int k=0;k<m;k++){
                mult[i][j]+=a[i][k]*b[k][j];
            }
        }
    }
    return mult;
 }
 // Transpose a matrix
vector<vector<double>> transpose(const vector<vector<double>>& A) {
    int n = A.size(), m = A[0].size();
    vector<vector<double>> T(m, vector<double>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            T[j][i] = A[i][j];
        }
    }
    return T;
}
/*
 void Relu_weighted_result
 (vector<vector<double>>&weights,
 vector<vector<double>>&prev_layor_activation,
 vector<vector<double>>&bias,
  vector<vector<double>>& activated_output
 ){
     // no of neurons in this layor--> NN
         int n=weights.size(),m=weights[0].size(),p=prev_layor_activation[0].size();
         //
         vector<vector<double>>mult(n,vector<double>(p,0.0));
          vector<vector<double>>ans(n,vector<double>(p,0.0));
          matrix_mult(weights,prev_layor_activation);
          matrix_add(mult,bias);
          // ans--> w.x+b
          Relu(ans);
          activated_output=ans;
          // Relu(ans)--> activation matrix for next neural layor
          return ;
     
 }*/
 
 /*
<------ MATRIX OPERATION ENDS HERE--->
 */

vector<vector<double>> softmax(const vector<vector<double>>& z) {
    int n = z.size();
    vector<vector<double>> result(n, vector<double>(1));
    double sum = 0.0;
    
    for (int i = 0; i < n; i++) {
        result[i][0] = exp(z[i][0]);
        sum += result[i][0];
    }
    for (int i = 0; i < n; i++) {
        result[i][0] /= sum;
    }
    return result;
}
/*
FORWARD PROPAGATION


*/

void forward_propagation(
    vector<vector<double>>&input,
    vector<vector<double>>&w1,vector<vector<double>>&b1,vector<vector<double>>&a1,
    vector<vector<double>>&w2,vector<vector<double>>&b2,vector<vector<double>>&a2,
    vector<vector<double>>&w3,vector<vector<double>>&b3,vector<vector<double>>&a3
    ){
        // input layor-->
        // z1= w1.(input) +  b1
        // b1-->
        vector<vector<double>>z1= matrix_add(matrix_mult(w1,input),b1);
         a1= Relu(z1);
         
         
         //hidden layor-->
         
         //z2= w2.A1 + b2 // Z[k]=w[k]* A[k-1] +b[k]
         
           vector<vector<double>>z2= matrix_add(matrix_mult(w2,a1),b2);
         a2= Relu(z2);
         
         
         
         
            //z3= w3.A2 + b3 // Z[k]=w[k]* A[k-1] +b[k]
         // outpt layor-->
           
           vector<vector<double>>z3= matrix_add(matrix_mult(w3,a2),b3);
         a3= softmax(z3);
        return;
    
}

vector<vector<double>> random_matrix(int rows, int cols) {
    vector<vector<double>> mat(rows, vector<double>(cols));
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(-1, 1);//-1,1 
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            mat[i][j] = dis(gen);
    return mat;
}


double truefunc(vector<double>input){//
    // g(x1,x2,x3..xm)=w1*x+w2*x2+...wm*xm+b
    double ans=0.0;
    for(int j=0;j<no_of_input;j++)
    ans+= (j+1.668766)*input[j];
    ans+=4.283;
    return  sigmoid(ans);//40.15353*x+5.954*y+7.866*z+10.3854;
}

int main() {//
      
         /* NEURAL NETWORK ARCHITECHCURE-->
   goal--> classifiying 10 (0,1,2..8,9) handwrtten digits by neural network
   
    INPUT LAYER--> 10 NEURONS (10 digits' images are inputs)
    1ST HIDDEN LAYOR-->7 NEURONS
   2ND HIDDEN LAYOR--> 5 HIDDEN NEURONS
   OUTPUT LAYOR--> 10 (NUERON)-->PROBABILITIES of being each digits
   */
   
      int xrow=10,xcol=1;
      /* 
      SIZE OF EACH MATRIX DETERMINING->
      x-->10*1
       w1--> 7*10 , b1->w1*x-->7*1
       a1 --> w1*x -->7*1
       
       //w2*a1
      w2-->7*5,b2--> w2*a1-->
      w3-->5*10
      */
    
      vector<vector<double>> x,w1,w2,w3,b1,b2,b3,a1,a2,a3;
      // input
      x=random_matrix(10,1);
      
      
      // weights
      w1= random_matrix(7,10);//w1*x // a1--> w1*x // w1--> [7,10]-->a1-->7*1
      w2= random_matrix(5,7);//w2*a1  //a2 --> w2*a1 // w2--> [5,7] -->a2-->5*1
      w3=random_matrix(10,5);//w3*a2 // a3--> w3*a2 --> 10*1
      
      
      // bias
      b1= random_matrix(7,1);
      b2= random_matrix(5,1);
      b3=random_matrix(10,1);
     forward_propagation(x,w1,b1,a1,w2,b2,a2,w3,b3,a3);
     
       cout << "Output probabilities (Softmax):\n";
    for (int i = 0; i < 10; i++) {
        cout << "Digit " << i << ": " << a3[i][0] << endl;
    }
  
    return 0;

}
