#include "stdafx.h"
#include "istool.h"
#include "DesignAnpassen.h"
#include "istoolDoc.h"
#include "shop.h"


#define CSS_CONTROL_TEXT "/*ShopPilot-css-control"
#define CSS_CONTROL_DESCRIPTION "//css-description"
#define PROPTYPE_STD	100
#define PROPTYPE_COLOR  101
#define PROPTYPE_FONT   102
#define PROPTYPE_FILE   103
#define PROPTYPE_NUMBER 104



// DesignAnpassen.cpp: Implementierungsdatei
//

// DesignAnpassen-Dialogfeld

IMPLEMENT_DYNAMIC(DesignAnpassen, CDialog)

DesignAnpassen::DesignAnpassen(CWnd* pParent )
	: CDialog(DesignAnpassen::IDD, pParent)
{
	m_bDescrArea = TRUE;
	m_bDotNetLook = TRUE;
	m_bHeader = TRUE;
	m_bMarkSortedColumn = TRUE;
	m_bColor = TRUE;
	m_bModifyFont = TRUE;
	m_bPropListCustomColors = FALSE;
	m_bPropListCategorized = TRUE;
	m_bShowDragContext = TRUE;
	m_bMarkChanged = TRUE;
	m_bHideFontProps = FALSE;

	pathnames.AddHead(pISTOOLDOC->m_shop.m_Catalog + "\\css\\_variables.scss");
	pathnames.AddHead(pISTOOLDOC->m_shop.m_Catalog + "\\shoppilot-bootstrap\\shoppilot-bootstrap-3.3.3\\sass\\_bootstrap-variables.scss");


	parse_stile();
}

DesignAnpassen::~DesignAnpassen()
{
}

void DesignAnpassen::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROPLIST_LOCATION, m_wndPropListLocation);
}


BEGIN_MESSAGE_MAP(DesignAnpassen, CDialog)
	ON_BN_CLICKED(IDOK, &DesignAnpassen::OnBnClickedOk)
END_MESSAGE_MAP()


// DesignAnpassen-Meldungshandler
BOOL DesignAnpassen::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectPropList;
	m_wndPropListLocation.GetClientRect(&rectPropList);
	m_wndPropListLocation.MapWindowPoints(this, &rectPropList);

	m_wndPropList.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER, rectPropList, this, (UINT)-1);
	m_wndPropList.EnableHeaderCtrl(TRUE,_T("Eigenschaft"),_T("Wert"));
	m_wndPropList.EnableDescriptionArea();
	m_wndPropList.SetVSDotNetLook(m_bDotNetLook);
	m_wndPropList.MarkModifiedProperties(m_bMarkChanged);

	m_wndPropList.SetAlphabeticMode(!m_bPropListCategorized);
	m_wndPropList.SetShowDragContext(m_bShowDragContext);


	POSITION fpos = pathnames.GetHeadPosition();
	while (fpos) {
		CString header = pathnames.GetAt(fpos);

		CMFCPropertyGridProperty* Group = new CMFCPropertyGridProperty(header);

		CObArray oba;
		CString key;
		CObject*  p_obj;

		POSITION pos = key_property_data.GetStartPosition();
		while(pos) {
			key_property_data.GetNextAssoc(pos,key,p_obj);
			oba.Add(p_obj);
		}
		type_value **prtr = (type_value**) oba.GetData();
		int size = oba.GetSize();

		qsort(prtr,size,sizeof(CObject*),(GENERICCOMPAREFN)Compare_for_Sorting);

//		qsort(oba.GetData(),oba.GetSize(),sizeof(type_value *),(GENERICCOMPAREFN)Compare_for_Sorting);

		for(int i=0; i < oba.GetSize(); ++i) {
			p_obj = oba[i];
			if (((type_value*) p_obj)->path == header) {
				if (((type_value*) p_obj)->type == CString("color")) {
					make_color_property(Group,((type_value*) p_obj)->varname,((type_value*) p_obj)->value, ((type_value*) p_obj)->description);
				}
				if (((type_value*) p_obj)->type == CString("font-family")) {
					make_font_property(Group, ((type_value*) p_obj)->varname,((type_value*) p_obj)->value, ((type_value*) p_obj)->description);
				}
				if (((type_value*) p_obj)->type == CString("width")) {
					make_number_property(Group, ((type_value*) p_obj)->varname,((type_value*) p_obj)->value, ((type_value*) p_obj)->description);
				}
			}
		}
		m_wndPropList.AddProperty(Group);
		pathnames.GetNext(fpos);
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

int  DesignAnpassen::Compare_for_Sorting(const void  *a ,const void *b) {
	type_value *aa = *(type_value**) a;
	type_value *bb = *(type_value**) b;

	int result = strcmp(aa->varname, bb->varname);
	return result;	
}

void DesignAnpassen::make_number_property(CMFCPropertyGridProperty* group, CString key,CString value, CString description) {
	CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(key,value, _T("Legt die Größe des Elements in px fest. ") + description);
    pProp->SetData(PROPTYPE_NUMBER);
	pProp->AllowEdit(TRUE);
	group->AddSubItem(pProp);
}


void DesignAnpassen::make_color_property(CMFCPropertyGridProperty* group, CString key,CString value, CString description) {

	COLORREF colref;
	value.Replace("#","0x00");
	colref = strtol(value, NULL, 0);

	CMFCPropertyGridColorProperty* pColorProp = new CMFCPropertyGridColorProperty(key, colref, NULL, _T("Legt die Farbe dieses Elements fest. ") + description);
    pColorProp->SetData(PROPTYPE_COLOR);
	pColorProp->EnableOtherButton(_T("Other..."),FALSE);
	pColorProp->EnableAutomaticButton(_T("Default"), ::GetSysColor(COLOR_3DFACE));
	group->AddSubItem(pColorProp);
}

void DesignAnpassen::make_font_property(CMFCPropertyGridProperty* group, CString key,CString value, CString description) {

	CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(key,value, _T("Legt den Font dieses Elements fest. ") + description);
    pProp->SetData(PROPTYPE_STD);
	pProp->AddOption(_T("Georgia, serif"));
	pProp->AddOption(_T("'Times New Roman', Times, serif"));
	pProp->AddOption(_T("'Palatino Linotype', 'Book Antiqua', Palatino, serif"));
	pProp->AddOption(_T("Arial, Helvetica, sans-serif"));
	pProp->AddOption(_T("'Arial Black', Gadget, sans-serif"));
	pProp->AddOption(_T("'Comic Sans MS', cursive, sans-serif"));
	pProp->AddOption(_T("Impact, Charcoal, sans-serif"));
	pProp->AddOption(_T("'Lucida Sans Unicode', 'Lucida Grande', sans-serif"));
	pProp->AddOption(_T("Tahoma, Geneva, sans-serif"));
	pProp->AddOption(_T("'Trebuchet MS', Helvetica, sans-serif"));
	pProp->AddOption(_T("Verdana, Geneva, sans-serif"));
	pProp->AddOption(_T("'Courier New', Courier, monospace"));
	pProp->AddOption(_T("'Lucida Console', Monaco, monospace"));
	pProp->AddOption(_T("'Open Sans'"));




    pProp->AllowEdit(FALSE);
	group->AddSubItem(pProp);
}

int DesignAnpassen::parse_stile(void)
{
	//open
	POSITION fpos = pathnames.GetHeadPosition();
	while (fpos) {
		CString scssfile = pathnames.GetAt(fpos);
		CStdioFile *fh = new CStdioFile(scssfile,CFile::modeRead | CFile::typeText );

		CString line;
		while(fh->ReadString(line)) {

			if(line.Find(CSS_CONTROL_TEXT) >= 0) {
				int type_def_pos = line.GetLength() - line.Find(":");
				CString type_def = line.Right(type_def_pos-1);
				if(fh->ReadString(line) && (type_def.GetLength() > 0)) {
					line.Replace(" ","");
					line.Replace("*/","");
					line.Replace("\t","");
					type_value* tv= new type_value;
					type_value * dummy;
					tv->type = type_def;
					tv->varname = line;

					tv->path = scssfile;
					CString value_def;
					CString description;
					if(!key_property_data.Lookup(tv->varname+tv->path,(CObject*&) dummy)) {
						key_property_data[tv->varname+tv->path] = tv; // Eintragen, falls noch nicht drin
						if(fh->ReadString(line)) {
							// den Wert extrahieren, dabei die nächsten drei Zeilen berücksichtigen
							int linecount = 0;
							while(!get_value_after_token(line, tv->varname, value_def, description)  && (linecount <=3)) {
								fh->ReadString(line);
								++linecount;
								if (description.GetLength()) {
									tv->description = description; 
								}
							}
						
							if (tv->type == "color") {
								tv->value = ReverseColor(value_def);
							} else if (tv->type == "width") {
								value_def.Replace(";","");
								value_def.Replace("p","");
								value_def.Replace("x","");
								tv->value = value_def;

							} else {
								value_def.Replace(";","");
								tv->value = value_def;
							}
						}
					}
				}
			}
		}
		fh->Close();
		pathnames.GetNext(fpos);
	}
	return 0;
}

// CSS Datei Updaten
int DesignAnpassen::update_stile(void) {
	//open
	POSITION fpos = pathnames.GetHeadPosition();
	while (fpos) {
		CString scssfile = pathnames.GetAt(fpos);
		CStdioFile *fh = new CStdioFile(scssfile,CFile::modeRead | CFile::typeText );
		CStringList content;
		CString buffer;
		while(fh->ReadString(buffer)) {
			content.AddTail(buffer);
		}
		fh->Close();
		POSITION pos = content.GetHeadPosition();
		while(pos) {
			CString line = content.GetAt(pos);
			if(line.Find(CSS_CONTROL_TEXT) >= 0) { //1. Zeile
				content.GetNext(pos);
				line = content.GetAt(pos); //2. Zeile Whitespaces und Kommentarende entfernen 
				line.Replace(" ","");
				line.Replace("*/","");
				line.Replace("\t","");
				type_value* tv;
				if(key_property_data.Lookup(line+scssfile,(CObject*&) tv)) {
					content.GetNext(pos);
					line = content.GetAt(pos); // 3. zu  erste zu ändernde Zeile
					int linecount = 0; // bis zu drei Zeilen weiter schauen
					while(!insert_value_after_token(line,tv->varname,tv->value) && (linecount <= 3)) {
						content.GetNext(pos);
						line = content.GetAt(pos);
						++linecount;
					} if (linecount <= 3) {
						content.SetAt(pos,line); 
					}

				}
			}
			content.GetNext(pos);
		}
	
		fh = new CStdioFile(scssfile,CFile::modeWrite | CFile::modeCreate | CFile::typeText );
	
		pos = content.GetHeadPosition();
		while(pos) {
			CString line = content.GetAt(pos) + "\n";
			fh->WriteString(line.GetBuffer(2048));
			content.GetNext(pos);
		}
		fh->Close();
		pathnames.GetNext(fpos);
	}
	return 0;
}


void DesignAnpassen::OnBnClickedOk()
{


	POSITION fpos = pathnames.GetHeadPosition();
	int headercnt = 0;
	while (fpos) {
		CString header = pathnames.GetAt(fpos);

		int count = m_wndPropList.GetProperty(headercnt)->GetSubItemsCount();
		for(int i = 0; i < count ; ++i) {
			CMFCPropertyGridProperty* pproprty = (CMFCPropertyGridProperty*) m_wndPropList.GetProperty(headercnt)->GetSubItem(i);
			if (pproprty->GetData() == PROPTYPE_COLOR) {
				CMFCPropertyGridColorProperty* pcolproprty = (CMFCPropertyGridColorProperty*) m_wndPropList.GetProperty(headercnt)->GetSubItem(i);
				COLORREF colref = pcolproprty->GetColor();

				CString cfstr;
				cfstr.Format("#%06x", colref);
				cfstr = ReverseColor(cfstr);
				CString key = pcolproprty->GetName();
				type_value * tv;
				key_property_data.Lookup(key+header,(CObject*&) tv);
				tv->value = cfstr;
			} else if(pproprty->GetData() == PROPTYPE_STD) {
				_variant_t v  = pproprty->GetValue(); 
				CString value = static_cast<CString>(v); 
				CString key = pproprty->GetName();
				type_value * tv;
				key_property_data.Lookup(key+header,(CObject*&) tv);
				tv->value = value;
			} else if (pproprty->GetData() == PROPTYPE_NUMBER) {
				_variant_t v  = pproprty->GetValue(); 
				CString value = static_cast<CString>(v); 
				CString key = pproprty->GetName();
				type_value * tv;
				key_property_data.Lookup(key+header,(CObject*&) tv);
				tv->value = value + "px";
			}
		}
		++headercnt;
		pathnames.GetNext(fpos);
	}
	CDialog::OnOK();

	update_stile();
}

// die Darstellung in der CSS und in der MFC ist genau umgedreht
CString DesignAnpassen::ReverseColor(CString input)
{
	CString in = input;
	in.Replace("#","");
	in.Replace(";","");
	in.Replace(" ","");
	CString left = in.Left(2);
	CString right = in.Right(2);
	CString mid = in.Mid(2,2);
	in = right + mid  + left;
	in="#" + in;
	return in;
}

// ermittelt einen CSS Wert nach einer Eigenschaft (token)
// dazu muss zunächst das token gefunden werden
// Wird kein Wert gefunden, wird false zurückgegeben
// Zusätzlich wird eine optional vorhandene Beschreibung abgespeichert
BOOLEAN DesignAnpassen::get_value_after_token(CString line, CString token, CString &value, CString &description) {
	int pos;
	if ((pos = line.Find(token,0)) >= 0) {
		if ((pos = line.Find(":",pos)) >= 0) {
			++pos;
			value =	line.Tokenize(";)",pos);
			value.Trim(" ");
			return true;
		}
	}
	if ((pos = line.Find(CSS_CONTROL_DESCRIPTION,0)) == 0) {
		if ((pos = line.Find(":",pos)) > 0) {
			++pos;
			description = "\n" +	line.Tokenize("\n",pos);
		}
	}
	return false;
} 


// ersetzt einen CSS Wert nach einer Eigenschaft (token)
// dazu muss zunächst das token gefunden werden
// Wird kein Wert gefunden, wird false zurückgegeben 
BOOLEAN DesignAnpassen::insert_value_after_token(CString &line, CString token, CString value) {
	int pos;
	if ((pos = line.Find(token,0)) >= 0) {
		if ((pos = line.Find(":",pos)) >= 0) {
			++pos;
			CString oldvalue =	line.Tokenize(";)",pos);
			oldvalue.Trim(" ");
			if (line.Replace(oldvalue,value)) { //auch mehrfache Ersetzung
				return true;
			}
		}
	}
	return false;
}			
 