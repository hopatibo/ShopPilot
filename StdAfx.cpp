// stdafx.cpp : source file that includes just the standard includes
//	istool.pch will be the pre-compiled header
//	stdafx.obj will contain the pre-compiled type information


#include "stdafx.h"

#if _MSC_VER > 1500
// siehe stdafx.h: #define COMPILE_MULTIMON_STUBS
#include "multimon.h"
#endif

// globale Zeichenkonstanten
CString  CC_iboshop("iboshop.cgi");
const CString  CC_jsfunct("jsfunct.js");
const CString  CC_ibocart("Ibocart.pm");
const CString  CC_ibouser("Ibouser.pm");
const CString  CC_ibodata("Ibodata.pm");
const CString  CC_ibolang("Ibolang.pm");
const CString  CC_mytexts("mytexts.pm");
const CString  CC_ibossp("Ibossp.pm");
const CString  CC_ibosb("Ibosb.pm");
const CString  CC_ibopay("Ibopay.pm");
const CString  CC_iboesd("Iboesd.pm");
const CString  CC_ibosicom("Ibosicom.pm");
const CString  CC_ibolib("Ibolib.pm");
const CString  CC_ibostatic("Ibostatic.pm");
const CString  CC_catalog_cat("catalog.cat");
const CString  CC_detail_cat("detail.cat");
const CString  CC_catalog_dbs("catalog.dbs");
const CString  CC_user_cat("user.cat");
const CString  SEP("!_!");

CString VERSION;
CString V_DATUM;
