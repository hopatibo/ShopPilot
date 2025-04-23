// Schnellansicht.h: Schnittstelle für die Klasse CSchnellansicht.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SCHNELLANSICHT_H__2AD47BE2_0AC1_11D2_AF40_444553540000__INCLUDED_)
#define AFX_SCHNELLANSICHT_H__2AD47BE2_0AC1_11D2_AF40_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CIstoolDoc;

class CSchnellansicht  
{
public:
	void Produkt(CString id);
	void Seite(CString id);
	CSchnellansicht(CIstoolDoc *dp);
	virtual ~CSchnellansicht();

private:
	CIstoolDoc* m_pdoc;
};

#endif // !defined(AFX_SCHNELLANSICHT_H__2AD47BE2_0AC1_11D2_AF40_444553540000__INCLUDED_)
