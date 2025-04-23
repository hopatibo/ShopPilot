function inwk(pgid,id,article,start,pack,min) {
	wkdate = new Date() ;
	var fullpath, varart,wknr; var xarticle = article.replace(/-/g,"");

	if (eval('document.Anz' + xarticle)) {
		wknr = eval('document.Anz' + xarticle + '.A' + xarticle).value 
	} 
	else {wknr = '1'}


	if (eval('document.Arv' + xarticle)) {
	var radioGroup = eval('document.Arv' + xarticle + '.variant')
	var value; for (var b = 0; b < radioGroup.length; b++) {
	if (radioGroup[b].checked) value = radioGroup[b].value;}
	if (value) varart= value
	else { alert (lang120); return;}
	} else if (eval('document.Alv' + xarticle)) {
		var list = eval('document.Alv' + xarticle + '.variant');
		if (!list.selectedIndex && !LB_DEFAULT!) {alert (lang120); return;}
		varart = list.options[list.selectedIndex].value;
	} else {
		varart = article;
	}
	if ((min > 1) && (wknr < min)) {alert (lang202); return;}
	if ((pack > 1) && (wknr%pack != 0)) {alert (lang200); return;}
	wknr = ':' + wknr;
	var li1,li2,li1i,li2i;
	li1 = eval('document.A' + xarticle + '1');
	if (li1) { 
		li1i = eval('document.A' + xarticle + '1.liste1.selectedIndex');
		if (!li1i && !LB_DEFAULT!) {alert (lang124); return;}
		if (!LB_FIRSTENTRYTEXT!) {--li1i;}
	}
	li2 = eval('document.A' + xarticle + '2');
	if (li2) {
		li2i = eval('document.A' + xarticle + '2.liste2.selectedIndex');
		if (!li2i && !LB_DEFAULT!) {alert (lang124); return;}
		if (!LB_FIRSTENTRYTEXT!) {--li2i;}
	}
	if (li1 && li2) {
		fullpath=pgid +',' + id +','+ varart + ':' + li1i + ':' + li2i + wknr + ',' + start + ',' + wkdate.getTime() 
	} else if (li1)  {
		fullpath=pgid +',' + id +','+ varart + ':' + li1i + wknr +',' + start + ',' + wkdate.getTime() 
	} else if (li2) {
		fullpath=pgid +',' + id +','+ varart + ':' + li2i + wknr + ',' + start + ',' + wkdate.getTime() 
	} else {
		fullpath=pgid +',' + id +','+ varart + wknr + ',' + start + ',' + wkdate.getTime() 
	}
	//Funktionsaufruf für JSPlacecart insertion Funktion muss von cgi in html geschreiben werden
	if(self.placecart_insertion){
	placecart_insertion(pgid,id,article,start,pack,min);
	}
	!WKACTION!;
}
function infav(pgid,id,article,start) { 
	wkdate = new Date() ;
	var fullpath;
	fullpath=pgid +',' + id +','+ article + ',' + start + ',' + wkdate.getTime();
	!FAVACTION!;
}
function delfav(pgid,id,article,start) { 
	wkdate = new Date() ;
	var fullpath;
	fullpath=pgid +',' + id +','+ article + ',' + start + ',' + wkdate.getTime();
	!DELFAVACT!;
}

