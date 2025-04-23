// StyleTempl.h: Schnittstelle für die Klasse CStyleTempl.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_STYLETEMPL_H__57C3B802_305A_11D2_AF41_444553540000__INCLUDED_)
#define AFX_STYLETEMPL_H__57C3B802_305A_11D2_AF41_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CStyleTempl : public CObject  
{
public:
	void UnRegisterAll();
	void RegisterFiles();
	void RegisterAddFile(CString file, boolean ext = false);
	void CopyFiles(CString srcdir, CString destdir, int css); 
	// cru: <-- parameter css gibt an welches der 6 Designs gewählt wurde (kopieren der richtigen css Datei)

	static CStyleTempl* root; //root
	static void Init(CString VorlagenVerz);
	static CStyleTempl* Find(CString xName);
	static CString m_VorlagenVerz;

	CStyleTempl *next;
	CStyleTempl *prev;

	CStyleTempl(CString xName);
	virtual ~CStyleTempl();
	CString Name;
	CStringList AllFiles;
	CStringList ExtFiles;

	CString inc_doctype;
	CString inc_head;
	CString inc_body_header;
	CString inc_body_footer;
	CString inc_body_left;
	CString inc_body_right;


	CString VerzTempl;
	CString ProduTempl;
	CString DetailTempl;

	CString CartTempl;
	CString Cart2Templ;

	CString NaviTempl;
	CString OrderTempl;
	CString SearchTempl;
	CString NotFoundTempl;

	CString LoginEingTempl;
	CString LoginOkTempl;
	CString LoginErrTempl;

	CString ErrTempl;
	CString OrderListTempl;
	CString BestellhinwTempl;

	CString ImpressumTempl;
	CString AGBTempl;

	CString MailMTempl;
	CString MailCTempl;

	CString dataBase;


	CStringList modules_needed;

};

#endif // !defined(AFX_STYLETEMPL_H__57C3B802_305A_11D2_AF41_444553540000__INCLUDED_)
