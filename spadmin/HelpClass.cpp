// HelpClass.cpp: Implementierung der Klasse CHelpClass.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdafx.h"
#include "HelpClass.h"
#include "Admin.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CHelpClass::CHelpClass()
{

}

CHelpClass::~CHelpClass()
{

}

CString CHelpClass::GetPrivilegesString(int privs, CString group)
{
	CString res = "";

	if (IsStandardRight(ADM_OPENPROJECT, group)) {
		if ((privs & ADM_OPENPROJECT) == 0)
			res += "-OpenProject ";
	} else {
		if ((privs & ADM_OPENPROJECT) > 0)
			res += "+OpenProject ";
	}
	if (IsStandardRight(ADM_SAVECATALOG, group)) {
		if ((privs & ADM_SAVECATALOG) == 0)
			res += "-SaveCatalog ";
	} else {
		if ((privs & ADM_SAVECATALOG) > 0)
			res += "+SaveCatalog ";
	}
	if (IsStandardRight(ADM_DOWNLOAD, group)) {
		if ((privs & ADM_DOWNLOAD) == 0)
			res += "-Download ";
	} else {
		if ((privs & ADM_DOWNLOAD) > 0)
			res += "+Download ";
	}
	if (IsStandardRight(ADM_CATALOGIMPORT, group)) {
		if ((privs & ADM_CATALOGIMPORT) == 0)
			res += "-CatalogImport ";
	} else {
		if ((privs & ADM_CATALOGIMPORT) > 0)
			res += "+CatalogImport ";
	}
	if (IsStandardRight(ADM_USERIMPORT, group)) {
		if ((privs & ADM_USERIMPORT) == 0)
			res += "-UserImport ";
	} else {
		if ((privs & ADM_USERIMPORT) > 0)
			res += "+UserImport ";
	}
	if (IsStandardRight(ADM_SUBCATIMPORT, group)) {
		if ((privs & ADM_SUBCATIMPORT) == 0)
			res += "-SubCatImport ";
	} else {
		if ((privs & ADM_SUBCATIMPORT) > 0)
			res += "+SubCatImport ";
	}
	if (IsStandardRight(ADM_UPLOAD, group)) {
		if ((privs & ADM_UPLOAD) == 0)
			res += "-Upload ";
	} else {
		if ((privs & ADM_UPLOAD) > 0)
			res += "+Upload ";
	}
	if (IsStandardRight(ADM_ORDEREXPORT, group)) {
		if ((privs & ADM_ORDEREXPORT) == 0)
			res += "-OrderExport ";
	} else {
		if ((privs & ADM_ORDEREXPORT) > 0)
			res += "+OrderExport ";
	}
	if (IsStandardRight(ADM_STATEXPORT, group)) {
		if ((privs & ADM_STATEXPORT) == 0)
			res += "-StatExport ";
	} else {
		if ((privs & ADM_STATEXPORT) > 0)
			res += "+StatExport ";
	}
	if (IsStandardRight(ADM_USERADMIN, group)) {
		if ((privs & ADM_USERADMIN) == 0)
			res += "-UserAdmin ";
	} else {
		if ((privs & ADM_USERADMIN) > 0)
			res += "+UserAdmin ";
	}
	if (IsStandardRight(ADM_MODIFYCATALOG, group)) {
		if ((privs & ADM_MODIFYCATALOG) == 0)
			res += "-ModifyCatalog ";
	} else {
		if ((privs & ADM_MODIFYCATALOG) > 0)
			res += "+ModifyCatalog ";
	}
	if (IsStandardRight(ADM_MODIFYUSER, group)) {
		if ((privs & ADM_MODIFYUSER) == 0)
			res += "-ModifyUser ";
	} else {
		if ((privs & ADM_MODIFYUSER) > 0)
			res += "+ModifyUser ";
	}
	if (IsStandardRight(ADM_MODIFYORDER, group)) {
		if ((privs & ADM_MODIFYORDER) == 0)
			res += "-ModifyOrder ";
	} else {
		if ((privs & ADM_MODIFYORDER) > 0)
			res += "+ModifyOrder ";
	}

	return res;
}

int CHelpClass::GetStandardPrivs(CString group)
{
	int res;
	
	if (group.Compare("Administrator") == 0) {
		res =	ADM_OPENPROJECT + ADM_SAVECATALOG + ADM_DOWNLOAD +
				ADM_CATALOGIMPORT + ADM_USERIMPORT + ADM_SUBCATIMPORT +
				ADM_UPLOAD + ADM_ORDEREXPORT + ADM_STATEXPORT + ADM_USERADMIN +
				ADM_MODIFYCATALOG + ADM_MODIFYUSER + ADM_MODIFYORDER;
	} else
	if (group.Compare("g1") == 0) {
		res =	ADM_OPENPROJECT + ADM_SAVECATALOG + 
				ADM_CATALOGIMPORT + ADM_USERIMPORT + ADM_SUBCATIMPORT +
				ADM_ORDEREXPORT + ADM_STATEXPORT + 
				ADM_MODIFYCATALOG + ADM_MODIFYUSER + ADM_MODIFYORDER;
	} else 
	if (group.Compare("g2") == 0) {
		res =	ADM_OPENPROJECT;
	} else 
		res = 0;
	return res;
}

bool CHelpClass::IsStandardRight(unsigned int r, CString group)
{
	int rights = GetStandardPrivs(group);
	if ((rights & r) > 0)
		return true;
	else 
		return false;
}
