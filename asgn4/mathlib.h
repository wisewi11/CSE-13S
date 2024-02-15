#ifndef __MATHLIB_H__
#define __MATHLIB_H__

#define EPSILON 1e-14
#define pi 3.14159265358979323846

/*
 * Compute the absolute value of x.
 */
double Abs(double x){
	if (x < 0){
		return -x
	} else{
		return x
	}
}


/*
 * Compute the square root of x >= 0.
 */
double Sqrt(double x){

	if (x < 0) {
		return nan("nan");
	}

	double old = 0.0;
	double new = 1.0;

	while (Abs(old - new) > EPSILON){

		old = new;
		new = 0.5 * (old + (x/old));
	}

	return new;
}	

/*
 * Compute the sine of x.
 */
double Sin(double x){
	double x = x % (2 * pi);

	double answer = x;
	double num = x;

	for (int i = 1; i <=10; i++){
		num = -num * x * x / ((2 * i) * (2 * i + 1));
		answer +=term;
	}

	return answer;

}

/*
 * Compute the cosine of x.
 */
double Cos(double x){

	double x = x % (2 * pi);

	double answer = x;
	double num = x;

	for (int i = 1; i<= 10; i++){
		num = -num * x * x / ((2 * i - 1) * (2 * i));
		answer += num;
	}

	return answer;


}

/*
 * Compute the tangent of x.
 *
 * NOTE:
 * Tan(M_PI / 2) will not be undefined for two reasons:
 * (1) the IEEE 754 double precision standard cannot perfectly represent
 *     pi in binary; and
 * (2) the Taylor-Maclaurin series used to approximate Cos(pi/2) will not
 *     converge to 0.
 *  Therefore, it will instead to converge to a very, very small
 *  number resulting in a very, very large value of Tan(pi/2).
 */
double Tan(double x){
	
	double x = x % (2 * pi);

	double answer = x;
	double num = x;

	for (int i = 1; i<= 10; i++){
		num = -num * x * x * (2 * i - 1) / (2 * i + 1);
		answer += num;

	}
	
	return answer;

}

#endif
