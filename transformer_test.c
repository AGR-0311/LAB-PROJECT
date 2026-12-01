#include<stdio.h>
float calculateTurnsRatio(float , float );

float calculateTurnsRatio(float V1,float V2)
{
    if(V2==0){
printf("error:v2 cannot be zero");
    }
    return V1/V2;
}
float calculateEfficiency(float , float);

float calculateEfficiency(float output, float input)
{
  return output/input*100;  
} 
float calculateLoading(float,float);

float calculateLoading(float apparentPower,float ratedPower){
    
   if(ratedPower==0){
    printf("error:ratedPower cannot be zero\n");
   }
   return (apparentPower/ratedPower)*100;
}
int main(void){
 
 
    /*calculation of turns ratio*/
 float V1 = 200;
 float V2 = 100;

 printf("The turns ratio of the transformer is %.2f\n",calculateTurnsRatio(V1,V2));
 //expected output:The turns ratio of the transformer is 2.00


 /*calculation of efficiency*/
 float input = 1000;
 float output = 900;

 if(input>0 && output>=0)
{
    printf("The efficiency of the transformer is %.2f%%\n",calculateEfficiency(output,input));
}
else{
    printf("error:invalid input or output\n");
}
//expected output;The efficiency of the transformer is 90.00%


/*calculation of loading*/
float apparentPower = 80;
float ratedPower = 100;

printf("percentage loading is %.2f%%\n",calculateLoading(apparentPower,ratedPower));
//expected output:percentage loading is 80.00%


/*calculations of losses*/

printf("total losses = copper loss + iron loss = %.2fW\n",input-output);
//expected output:total losses = copper loss + iron loss = 100W  
    return 0;
}