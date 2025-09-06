/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/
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
    vector<double>w(no_of_input,0.0);//w-->weights
   int epochs=0.8e4;int gap=200;
   double learning_rate=10;
   
 double sigmoid(double z){
     // f(x)= sigmoid (g(x1,x2,x3..xm));//
      //if(z < -30) return 1e-13;
    //if(z > 30) return 1 - 1e-13;
     return 1.0/(1+exp(-z));//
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
    //
    int n=1e4;
    vector<vector<double>>input(n,vector<double>(no_of_input,0.0));
    vector<double> inputx(n),inputy(n),inputz(n),output(n);
     random_device rd;                     // Seed
    mt19937 gen(rd());                    // Mersenne Twister engine
    uniform_real_distribution<> dis(-1.0, 1.0);  // Distribution range
    
  for(int i=0;i<n;i++){
       double val;
      
      for(int j=0;j<no_of_input;j++){
          val=dis(gen);
          input[i][j]=val;
      }
      output[i] = truefunc(input[i]);
       // output[i]=((truefunc(input[i]))>0.5)?1.0:0.0;// input[i]--> no_of_input size ar akta vector
    }
   
   


   // f(x,y)=w1*x+w2*y+b
   for(int j=1;j<=epochs;j++){
       double dw1=0.0,dw2=0.0,dw3=0.0,db=0.0;
       vector<double>differtiation(no_of_input,0.0);
       double error=0.0;
       for(int i=0;i<n;i++){
           double predicted=0.0;
           for(int k=0;k<no_of_input;k++) predicted+=w[k]*input[i][k];
           predicted+=b;
           double pred = sigmoid(predicted);
           //w1*inputx[i]+w2*inputy[i]+w3*inputz[i]+b ;
           for(int k=0;k<no_of_input;k++) differtiation[k]+= (pred-output[i])*input[i][k];
           //
            db+=(pred- output[i]);
            //
            error +=abs(pred - output[i]);//*(w1*inputx[i]+w2*inputy[i]+b - output[i]);
           
       }
        for(int k=0;k<no_of_input;k++) differtiation[k]/=n;
       
       db/=n;
       //if (epochs > 10000) learning_rate *= 0.9999;

       for(int k=0;k<no_of_input;k++) w[k]-=learning_rate*differtiation[k];
       /*
       w1-= learning_rate*(dw1);
        w2-= learning_rate*(dw2);
           w3-= learning_rate*(dw3);
           */
       b-=learning_rate*(db);
       if(j%gap==0)
       cout<<" epoch :"<<j<<" w1= "<<w[0]<<" w2= "<<w[1]<<" w3= "<<w[2]<<", b " 
       <<b<<", avg error " << error/n<<endl;
   }
   cout<<"interation completed"<<endl;
   
   
     cout<<"final Result-->"<<endl;
   for(int i=0;i<no_of_input;i++){
       cout<<"w["<<i+1<<"] ->"<<w[i]<<" ";
   }
   // testing data
   uniform_real_distribution<> dis2(-110.0, 100.0);
    for(int i=0;i<n;i++){
       double val;
      
      for(int j=0;j<no_of_input;j++){
          val=dis2(gen);
          input[i][j]=val;
      }
      
        output[i]=((truefunc(input[i]))>0.5)?1.0:0.0;// input[i]--> no_of_input size ar akta vector
    }
      double error=0.0;
      int cnt_errors=0;
           for(int i=0;i<n;i++){
           double predicted=0.0;
           for(int k=0;k<no_of_input;k++) predicted+=w[k]*input[i][k];
           predicted+=b;
           double pred = sigmoid(predicted);
           //w1*inputx[i]+w2*inputy[i]+w3*inputz[i]+b ;
          // for(int k=0;k<no_of_input;k++) differtiation[k]+= (pred-output[i])*input[i][k];
           //
          //  db+=(pred- output[i]);
          //if(pred!=output[i])
            //
            if(pred<=0.8 && pred>=0.2 && abs(pred-output[i])<=0.1)cnt_errors++;// [0.2,0.9]
            if(i%gap==0) cout<<"predicted val "<<pred<< "  output: "<<output[i]<<endl;
           // if(pred>=0.9)pred=1;
            //if(pred<=0.1)pred=0;
            error +=abs(pred - output[i]);//*(w1*inputx[i]+w2*inputy[i]+b - output[i]);
            
           
       }
       cout<<" mismatch errors"<<cnt_errors<<endl;
        cout<<"avg error"<<error/n<<endl;
       
 


    return 0;

}
