/*
 * battery2.h
 *
 *  Created on: Sep 8, 2018
 *      Author: yhkim
 */

#ifndef LINREGRESS_H_
#define LINREGRESS_H_
#ifdef __cplusplus
extern "C" {
#endif

typedef struct _LinRegressSample
{
	float x;
	float y;
} LinRegressSample;

double linregress(LinRegressSample data[], int sample_size, double *intercept);
#ifdef __cplusplus
}
#endif

#endif /* LINREGRESS_H_ */
