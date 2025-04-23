#include "stdafx.h"
#include "waehrung.h"
#include "mylists.h"

CWaehrung::CWaehrung() {
	aname = "";
	format = "";
	faktor = 0;
	id = -1;
	formatid = -1;
}

CWaehrung::CWaehrung(unsigned int iID, CString straName, CString strFormat, CString strFreiformat, 
					 double dFaktor, int iFormatid) {
	aname = straName;
	format = strFormat;
	faktor = dFaktor;
	id = iID;
	formatid = iFormatid;
	freiformat = strFreiformat;
}
void CWaehrung::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		ar << id;
		ar << aname;
		ar << format;
		ar << formatid;
		ar << faktor;
		ar << freiformat;
	}
	else
	{	// loading code
		ar >> id;
		ar >> aname;
		ar >> format;
		ar >> formatid;
		ar >> faktor;
		ar >> freiformat;
	}
}


/* Schreibt die gültigen Währungen nach pOut und gibt die Anzahl der eingatragenen Elemente zurück */
unsigned int CWaehrung::getWaehrungen(CStringList *pOut)
{
	pOut->RemoveAll();
	pOut->AddTail("EUR");
	pOut->AddTail("€");
	pOut->AddTail("USD");
	pOut->AddTail("$");
	pOut->AddTail("CHF");
	pOut->AddTail("CZK");
	pOut->AddTail("DKK");
	pOut->AddTail("EEK");
	pOut->AddTail("GBP");
	pOut->AddTail("£");
	pOut->AddTail("HUF");
	pOut->AddTail("LTL");
	pOut->AddTail("LVL");
	pOut->AddTail("MTL");
	pOut->AddTail("PLN");
	pOut->AddTail("SEK");
	pOut->AddTail("SIT");
	pOut->AddTail("SKK");
	pOut->AddTail("ISK");
	pOut->AddTail("NOK");
	pOut->AddTail("BGN");
	pOut->AddTail("HRK");
	pOut->AddTail("RUB");
	pOut->AddTail("ROL");
	pOut->AddTail("AUD");
	pOut->AddTail("CAD");
	pOut->AddTail("CNY");
	pOut->AddTail("HKD");
	pOut->AddTail("IDR");
	pOut->AddTail("KRW");
	pOut->AddTail("MYR");
	pOut->AddTail("NZD");
	pOut->AddTail("PHP");
	pOut->AddTail("SGD");
	pOut->AddTail("THB");
	pOut->AddTail("ZAR");
	
	return pOut->GetCount();
}

/* Gibt die Währung für ein Alias zurück, oder den Eingabeparameter wenn kein Alias */
CString CWaehrung::getStdCurrency(CString strAlias)
{
	if (strAlias == "€") return "EUR";
	if (strAlias == "$") return "USD";
	if (strAlias == "£") return "GBP";
	return strAlias;
}

#include "WaehrungXMLFactors.h"
bool CWaehrung::UpdateAllCurrencysToEZB(CString strHauptwaehrung, CWaehrungList* pCurrencys, bool bShowErrors) {
	VERIFY(pCurrencys);
	CWaehrungXMLFactors xml;
	
	if (strHauptwaehrung.IsEmpty()) {
		if (bShowErrors) AfxMessageBox("Keine Hauptwährung gefunden.\nAbbruch.");
		return false;
	}

	if (!xml.ReadFactorsFromEZB()) { // Onlinedaten herunterladen
		if (bShowErrors)
			AfxMessageBox("Die Kurse konnten nicht eingelesen werden.\nVersuchen Sie es später noch einmal.");
		return false;
	}
	
	double facHaupt = xml.getFactor(CWaehrung::getStdCurrency(strHauptwaehrung));
	if (!facHaupt) {
		if (bShowErrors)
			AfxMessageBox("Kurs der Währung " + strHauptwaehrung + " konnte nicht gelesen werden.\nAbbruch.");
		return false;
	}
	
	POSITION pos = pCurrencys->GetHeadPosition();
	while (pos) {
		CWaehrung* pw = pCurrencys->GetAt(pos);

		if (pw->aname != "(keine)") {
			double facAlt   = xml.getFactor(CWaehrung::getStdCurrency(pw->aname));
			if (!facAlt) {
				if (bShowErrors)
					AfxMessageBox("Kurs der Währung " + pw->aname + " konnte nicht gelesen werden.\nKurs wird nicht aktualisiert!");
			} else {
				pw->faktor = facAlt / facHaupt;
			}
		}

		pCurrencys->GetNext(pos);
	}
	return true;
}
