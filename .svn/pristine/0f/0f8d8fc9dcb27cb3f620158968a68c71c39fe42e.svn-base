#include "stdafx.h"
#include ".\waehrungxmlfactors.h"

CWaehrungXMLFactors::CWaehrungXMLFactors(void)
{
	m_bLoaded = false;
}

CWaehrungXMLFactors::~CWaehrungXMLFactors(void)
{
}

/* Kurse aus XML einlesen und Werte in Arrays schreiben */
bool CWaehrungXMLFactors::ReadFactorsFromEZB(void)
{
	CString url = "http://www.ecb.int/stats/eurofxref/eurofxref-daily.xml";
	CInternetSession sess(NULL, 1, INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, INTERNET_FLAG_DONT_CACHE);
	CStdioFile* pIn = NULL;
	try {
		pIn = sess.OpenURL(url);
		CString line;
		m_currencys.RemoveAll();
		m_factors.RemoveAll();
		// Suchen und eintragen der Kurse
		while (pIn->ReadString(line)) {
			int iStartName, iEndName, iStartVal, iEndVal;
			
			iStartName = line.Find("<Cube currency='");
			if (-1 != iStartName) {
				iStartName += 16;
				iEndName = line.Find("'", iStartName);

				iStartVal = line.Find("rate='", iEndName);
				iStartVal += 6;
				iEndVal = line.Find("'", iStartVal);

				CString name = line.Mid(iStartName, iEndName-iStartName);
				CString val  = line.Mid(iStartVal, iEndVal-iStartVal);
				val.Replace(".", ",");
				double dVal = atof(val);

				if (val) {
					m_currencys.Add(name);
					m_factors.Add(dVal); // 
				}
			}

		}
		
		m_bLoaded = true;
		return true;
		
	} catch (CInternetException* pEx) {
		TCHAR sz[1024];
		pEx->GetErrorMessage(sz, 1024);
		AfxMessageBox(sz);
		pEx->Delete();
	}

	return false;
}

/* Gibt Kurs einer Währung zurück, 1.0 wenn EUR abgefragt wird. */
double CWaehrungXMLFactors::getFactor(CString strCurrency)
{
	if (!m_bLoaded) {
		if (AfxMessageBox("Die Kurse werden nun eingelesen.\nDazu ist eine Internetverbindung erforderlich.\nFortfahren?", MB_YESNO) == IDYES) {
			if (!ReadFactorsFromEZB()) {
				AfxMessageBox("Die Kurse konnten nicht eingelesen werden.\nVersuchen Sie es später noch einmal.");
				return 0.;
			}
		} else {
			return 0.;
		}
	}	
	if (strCurrency.CompareNoCase("EUR") == 0) return 1.; // Ist nicht in XML Daten eingetragen, da Grundwährung
	for (int i = 0; i < m_currencys.GetSize(); i++) {
		if (strCurrency.CompareNoCase(m_currencys[i]) == 0) {
			return m_factors[i];
		}
	}
	return 0.;
}
