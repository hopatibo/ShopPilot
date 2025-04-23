#pragma once
#include "afx.h"

class CWaehrungXMLFactors :
	public CObject
{
public:
	CWaehrungXMLFactors(void);
	~CWaehrungXMLFactors(void);

	bool m_bLoaded;
private:
	CArray<CString>		m_currencys;
	CArray<double>		m_factors;
public:
	bool ReadFactorsFromEZB(void);
private:
	
public:
	double getFactor(CString strCurrency);
};
