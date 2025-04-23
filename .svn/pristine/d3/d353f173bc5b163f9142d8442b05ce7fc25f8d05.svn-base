
### xcode ###############################
# daten kodieren
#
sub xcode {
	my $k =0;
	foreach $i (unpack("C*",pack("A*",$_[0]))) {
		if ($k % 4 == 0) {$y  = "0";} 
		$i = $i ^ (0xff & $y); $i = sprintf("%02x",$i);
		push (@n,$i);$y = ($y >> 8); ++$k;}
	return join('',@n);
}


### mylogdown ##########################################################################
# download logfile
sub mylogdown {
	$year += 1900; ## Y2K
	$file = $temp_cart_dir . "/shoplog_$year-$mon-$mday-$hour-$min-$sec.txt";
	if ($key == int("63930")) {
		if ($prod == 1) { ##umbenennen und kopieren
			unlink($temp_shop_log);
			close LOG; ## für NT
			rename($shoplog,$temp_shop_log); 
			open(SL,"<$temp_shop_log")  ||  &ack_sys_err("26 $temp_shop_log doesn't exist $!\n"); 
			open(DATA, "> $file")  ||  &ack_sys_err("27 can't create $file  $!\n"); 
			my $lncnt = 0; my $bytes = 0;
			while (<SL>) {
				$bytes += length($_); ++$lncnt;
				print DATA $_;
			}
			close(DATA); close(SL);
			print "Content-type: text/plain\n\n";
			print ";$lncnt;$bytes;\n";
			exit;
		} elsif ($prod == 2) { ## infos abfragen
			open(SL,"<$shoplog")  ||  &ack_sys_err("29 $shoplog doesn't exist $!\n"); 
			my $lncnt = 0; my $bytes = 0;
			while (<SL>) { $bytes += length($_); ++$lncnt; }
			close(SL);
			print "Content-type: text/plain\n\n";
			print ";$lncnt;$bytes;\n";
			exit;
		}
		&ack_sys_err("no permission to access (2)\n");
	}
	&ack_sys_err("no permission to access (1)\n");
}

### myshowcart ##########################################################################
# show the cart content
# parameter template file
# carttarget
# output expieres immediatly if 1
# output to buffer
# xmlbuffer flag if 1 
sub myshowcart {
	$file=$_[0];  #Seitennummer 6 oder 60 falls !ismail oder leer
	my $carttarget = $_[1];
	my $output_exp = $_[2];
	my $buffername = $_[3];
	my $xmlbuffer  = $_[4]; # Flag zeigt XML Buffer an
	my $embed	   = $_[5];

	#print LOG "D, myshowcart  $_[0] , $_[1] , $_[2] , $_[3] , $_[4], $_[5] \n";

	my $ismail = ! ((!length($buffername)) || ($embed));
	
	if (!$ismail) { ## nur für HTML-Seite 
## nicht für HTML-Mail oder xml, da die Daten schon in order gelesen werden
		get_cart(); ## setzt $prodlist_sql
		readCatalog("",$prodlist_sql,2);
		buildProduktArray();
		if ($file == 6) {
			$file = "$catalog_home/$template[$PGIDS_PAGEINDEX{6}]";
		} elsif ($file == 60) {
			$file = "$catalog_home/$pimage[$PGIDS_PAGEINDEX{6}]";
		}
	}

	plog "D, $catalog_home,$file,$gzahlungsart_selected ,$zahlungstemplates[0] \n";

	my $cont = "weiter";

	# ist es das Bestellformular ?
	if ($file eq "")  { ## ja
		## Vorlage für Zahlungsart bestimmen
		if ($#zahlungstemplates > 1) { ## 0 für leere Zahlungsart
			if (($gzahlungsart_selected != $unknown) && $gzahlungsart_selected) {
				$file = $catalog_home .  "/" . $zahlungstemplates[$gzahlungsart_index];
			} else {no_zahlart();return;} ## keine Zahlungsart angegeben
		}
		#   Bestellhinweise vorhanden ?
		if ((defined($PGIDS_PAGEINDEX{'4'})) && ($prod ne $cont)) {
			$file = $catalog_home .  "/" . $template[$PGIDS_PAGEINDEX{'4'}];
		} else {
			# gibt es mehrere Zahlungsart Templates ?
			if ($#zahlungstemplates <= 1) { ## nur eine Zahlungsart
				cart_zahl(1); ##default Zahlungsart festhalten
				$file = $catalog_home .  "/" . $zahlungstemplates[1]
			}
		}
	}
	if (!length($buffername)) { ## nicht für mail und embedded
		pheader($output_exp);
	}

#    plog "D--myshowcart-----  $file $#product_id \n";

	local @lines;
	read_templ($file,$#product_id);
	calculateInvoice();

	my %ccount = ();
	my $i_itemcnt = 0;

#--------------------------------------------------------------

	my $sum=0; my $count=0;
	my %icount = ();

	foreach $i (@extitemname) {
		$icount{$i} = 0;
	}
	foreach $i (@extitemexname) { ##subkatalog
		$icount{$i} = 0;
	}

	foreach $ln (@lines) {
		$_ = $ln;
  	    if (/HEAD>/i) { $_ = wkheader($_, $file) if (!length($buffername));}
		if (/__/) {
      		## muss auch vor standardids stehen
		    if (/__$ph_wkprodsum\__/o) {$sum = &fpf($zwischensumme);$_ =~ s/__$ph_wkprodsum\__/$sum/;}

 			$_ = &standardids($_,1,$ismail); ## Kennzeich WK für ph_back, es ist mail
			# bei mail kommen alle Werte aus dem Formular

			if (!$ismail) { ## für HTML-Seite / nicht für HTML-Mail

				if (/$ph_order2/o) { # Bestellformular aus Bestellhinweis aufrufen, $prod = $cont
	 				if (!$secure) {
						$_ =~ s|(http://)?$ph_order2|$script_home/iboshop.cgi?showidfr$CLD$key$CLD$cont|o;
					} else {
						$_ =~ s|(http://)?$ph_order2|$sec_script_home/iboshop.cgi?sshowidfr$CLD$key$CLD$cont|o;
					}
				}
				if (/$ph_sorder2/o) { # Secure Bestellformular aus Warenkorb aufrufen
					$_ =~ s|(http://)?$ph_sorder2|$sec_script_home/iboshop.cgi?sshowidfr$CLD$key|o;
				}
			}
			if (/$ph_id/o) {
				if ($ccount{$ph_id}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_id};
				if ($i_itemcnt <= $#product_cnt) {
					$_ =~ s/$ph_id/$product_id[$i_itemcnt]$czusatz1id[$i_itemcnt]$czusatz2id[$i_itemcnt]/;
				} else { $_ =~ s/$ph_id//;}
			}
			if (/$ph_id2/) { # für xcount_chg
				if ($ccount{$ph_id2}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_id2};
				if ($i_itemcnt <= $#product_cnt) {
					 $_ =~ s/$ph_id2/$raw_product_id[$i_itemcnt]/; 
				} else { $_ =~ s/$ph_id2//;}
			}
		    if (/$ph_product/o) {
				if ($ccount{$ph_product}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_product};
				if ($i_itemcnt <= $#product_cnt) {
					my $prod = $cdesc[$i_itemcnt]; 
					if($xmlbuffer) {$prod =~ s/<[^>]*>//g;} ##HTML entf.
					$_ =~ s/$ph_product/$prod/;
					} else { $_ =~ s/$ph_product//;	}
		    }
		    if (/$ph_hproduct/o) {
				if ($ccount{$ph_hproduct}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_hproduct};
				if ($i_itemcnt <= $#product_cnt) {
					my $prod = $chdesc[$i_itemcnt]; 
					if($xmlbuffer) {$prod =~ s/<[^>]*>//g;} ##HTML entf.
					$_ =~ s/$ph_hproduct/$prod/;
					} else { $_ =~ s/$ph_hproduct//;	}
		    }
		    if (/__$ph_count\__/o) {
				if ($ccount{$ph_count}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_count};
				if ($i_itemcnt <= $#product_cnt) {
					$count = $count + $product_cnt[$i_itemcnt];
					  $_ =~ s/__$ph_count\__/$product_cnt[$i_itemcnt]/;
					} else {  $_ =~ s/__$ph_count\__//;	}
		    }
		    if (/$ph_count_chg/o) {
				if ($ccount{$ph_count_chg}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_count_chg};
				if ($i_itemcnt <= $#product_cnt) {
					foreach $ex (@extitemname) {
						$m = "cex$ex";
						if ($ex eq "WKPACK") {$i_wk_pack = extr($$m[$icount{$ex}]);}
						if ($ex eq "WKMIN")  {$i_wk_min = extr($$m[$icount{$ex}]);}
					}
					foreach $ex (@extitemexname) { ## subkatalog Items
						$m = "cex$ex";
						if ($ex eq "WKPACK") {$i_wk_pack = extr($$m[$icount{$ex}]);}
						if ($ex eq "WKMIN")  {$i_wk_min = extr($$m[$icount{$ex}]);}
					}
					if (!$i_wk_min)  {$i_wk_min  =1;}
					if (!$i_wk_pack) {$i_wk_pack =1;}
					$xarticle=$product_id[$i_itemcnt]; $xarticle=~ s/-//g;
 					$formtext="<FORM NAME=\"Anz$xarticle\" OnSubmit=\"return chgwk('$xarticle',$i_wk_pack,$i_wk_min,$product_cnt[$i_itemcnt])\" METHOD=POST ACTION=\"$script_home/iboshop.cgi?chgcart$pgid$CLD$key$CLD$raw_product_id[$i_itemcnt]\" $carttarget>"
							 ."<INPUT NAME=\"$raw_product_id[$i_itemcnt]\" SIZE=\"4\" MAXLENGTH=\"4\" VALUE=$product_cnt[$i_itemcnt]>"
							 ."<INPUT TYPE=SUBMIT VALUE=\"" . $RES{"$lng-TEXT022"} ."\"></FORM>";
					 $count = $count + $product_cnt[$i_itemcnt];
					 $_ =~ s/$ph_count_chg/$formtext/;
				} else { $_ =~ s/$ph_count_chg//;}
		    }
		    if (/$ph_xcount_chg/) {
				if ($ccount{$ph_xcount_chg}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_xcount_chg};
					if ($i_itemcnt <= $#product_cnt) {
						my $xtext="\"$script_home/iboshop.cgi?chgcart$pgid$CLD$key$CLD$raw_product_id[$i_itemcnt]\" $carttarget";
						$_ =~ s/$ph_xcount_chg/$xtext/;
					} else { $_ =~ s/$ph_xcount_chg//;}
		    }
		    if (/__$ph_ustsatz\__/o) { ## Steuersatz pro Produkt
				if ($ccount{$ph_ustsatz}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_ustsatz};
				if ($i_itemcnt <= $#product_cnt) {
				  my $ust = sprintf("%.1f%%",$custsatz[$i_itemcnt]);
				  $ust =~ s/\./$DLIM/; ## Punkt ersetzen
				  $_ =~ s/__$ph_ustsatz\__/$ust/;
				  ++$uc;
				} else { $_ =~ s/__$ph_ustsatz\__//;}
		    }
		    if (/__$ph_price\__/o) {
				if ($ccount{$ph_price}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_price};
				if ($i_itemcnt <= $#product_cnt) {
					 my $price = $cprice[$i_itemcnt];
					 if(!$xmlbuffer) {$price = &fp($price);}
					 else {$price = sprintf("%.2f",$price);}
					 $_ =~ s/__$ph_price\__/$price/;
				} else { $_ =~ s/__$ph_price\__//;}
		    }
		    if (/$ph_netto/o) {
				if ($ccount{$ph_netto}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_netto};
				if ($i_itemcnt <= $#product_cnt) {
					 my $price = &fpf(ptonum($cprice[$i_itemcnt])/(1+$custsatz[$i_itemcnt]/100));
					 $_ =~ s/$ph_netto/$price/;
				} else { $_ =~ s/$ph_netto//;}
		    }
		    if (/$ph_singlesum/o) {	  
				if ($ccount{$ph_singlesum}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_singlesum};
				if ($i_itemcnt <= $#product_cnt) {
					  my $price = ($compute_price[$i_itemcnt]*$product_cnt[$i_itemcnt]);
 					  if(!$xmlbuffer) {$price = &fp($price);}
					  else {$price = sprintf("%.2f",$price);}
					  $_ =~ s/$ph_singlesum/$price/;
				} else { $_ =~ s/$ph_singlesum//; }
		    }

			if (/$ph_zusatz/o) {
				if ($ccount{$ph_zusatz}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_zusatz};
				if ($i_itemcnt <= $#product_cnt) {
						$_ =~ s/$ph_zusatz/$czusatztext[$i_itemcnt]/;
				} else {$_ =~ s/$ph_zusatz//;}
			}
			if (/$ph_ergaenz1/o) {
				if ($ccount{$ph_ergaenz1}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_ergaenz1};
				if ($i_itemcnt <= $#product_cnt) {
						$_ =~ s/$ph_ergaenz1/$cergaenz1[$i_itemcnt]/;
				} else {$_ =~ s/$ph_ergaenz1//;}
			}
			if (/$ph_ergaenz2/o) {
				if ($ccount{$ph_ergaenz2}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_ergaenz2};
				if ($i_itemcnt <= $#product_cnt) {
						$_ =~ s/$ph_ergaenz2/$cergaenz2[$i_itemcnt]/;
				} else {$_ =~ s/$ph_ergaenz2//;}
			}
			if (/$ph_ergaenz3/o) {
				if ($ccount{$ph_ergaenz3}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_ergaenz3};
				if ($i_itemcnt <= $#product_cnt) {
						$_ =~ s/$ph_ergaenz3/$cergaenz3[$i_itemcnt]/;
				} else {$_ =~ s/$ph_ergaenz3//;}
			}
			if (/$ph_ergaenz4/o) {
				if ($ccount{$ph_ergaenz4}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_ergaenz4};
				if ($i_itemcnt <= $#product_cnt) {
						$_ =~ s/$ph_ergaenz4/$cergaenz4[$i_itemcnt]/;
				} else {$_ =~ s/$ph_ergaenz4//;}
			}
			if (/$ph_stafm1/o) {
				if ($ccount{$ph_stafm1}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_stafm1};
				if (($i_itemcnt <= $#product_cnt) && extr($cstafm1[$i_itemcnt])) {
					  $_ =~ s/$ph_stafm1/$cstafm1[$i_itemcnt]/;
				} else { $_ =~ s/$ph_stafm1//; }
			}
			if (/$ph_stafm2/o) {
				if ($ccount{$ph_stafm2}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_stafm2};
				if (($i_itemcnt <= $#product_cnt)  && extr($cstafm2[$i_itemcnt])) {
					  $_ =~ s/$ph_stafm2/$cstafm2[$i_itemcnt]/; 
				} else { $_ =~ s/$ph_stafm2//; }
			}
			if (/$ph_stafm3/o) {
				if ($ccount{$ph_stafm3}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_stafm3};
				if (($i_itemcnt <= $#product_cnt) && extr($cstafm3[$i_itemcnt])) {
					  $_ =~ s/$ph_stafm3/$cstafm3[$i_itemcnt]/;
				} else { $_ =~ s/$ph_stafm3//; }
			}
			if (/$ph_stafm4/o) {
				if ($ccount{$ph_stafm4}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_stafm4};
				if (($i_itemcnt <= $#product_cnt) && extr($cstafm4[$i_itemcnt])) {
					  $_ =~ s/$ph_stafm4/$cstafm4[$i_itemcnt]/;
				} else { $_ =~ s/$ph_stafm4//; }
			}
			if (/__$ph_stafp1\__/o) {
				if ($ccount{$ph_stafp1}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_stafp1};
				if (($i_itemcnt <= $#product_cnt) && extr($cstafm1[$i_itemcnt])) {
					my $p = &fp($cstafp1[$i_itemcnt]);
					  $_ =~ s/__$ph_stafp1\__/$p/; 
					} else { $_ =~ s/__$ph_stafp1\__//; }
			}
			if (/__$ph_stafp2\__/o) {
				if ($ccount{$ph_stafp2}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_stafp2};
				if (($i_itemcnt <= $#product_cnt) && extr($cstafm2[$i_itemcnt])) {
						my $p = &fp($cstafp2[$i_itemcnt]);
		 			    $_ =~ s/__$ph_stafp2\__/$p/; 
					} else { $_ =~ s/__$ph_stafp2\__//; }
			}
			if (/__$ph_stafp3\__/o) {
				if ($ccount{$ph_stafp3}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_stafp3};
				if (($i_itemcnt <= $#product_cnt) && extr($cstafm3[$i_itemcnt])) {
 					  my $p = &fp($cstafp3[$i_itemcnt]);
					  $_ =~ s/__$ph_stafp3\__/$p/;
					} else { $_ =~ s/__$ph_stafp3\__//; }
			}
			if (/__$ph_stafp4\__/o) {
				if ($ccount{$ph_stafp4}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_stafp4};
				if (($i_itemcnt <= $#product_cnt) && extr($cstafm4[$i_itemcnt])) {
 					  my $p = &fp($cstafp4[$i_itemcnt]);
					  $_ =~ s/__$ph_stafp4\__/$p/;
					} else { $_ =~ s/__$ph_stafp4\__//; }
			}
		    if (/$ph_totalsum/o) {
				my $sum = $cp_sumto;
				if(!$xmlbuffer) { $sum= &fpf($cp_sumto);}
				else {$sum = sprintf("%.2f",$sum);}
				$_ =~ s/$ph_totalsum/$sum/;
			}
		    if (/$ph_totalsum_netto/o) {$sum = &fpf($cp_sumto - $cp_taxto); $_ =~ s/$ph_totalsum_netto/$sum/;}

	#Umsatzsteuer
		    if (/$ph_tax/o) { ## Umsatzsteuer
				my $tax;
				if(!$xmlbuffer) {					
					if (($ustbetrag > 0.001) || ($h_ust_immer_anz > 0)) { 
						my $tax = &fpf($ustbetrag);
						$_ =~ s/$ph_tax/$tax/;
					} else {$_ =~ s/$ph_tax//;}
				} else {
						$tax =sprintf("%.2f",$ustbetrag);
						$_ =~ s/$ph_tax/$tax/;
				}
		    }
		    if (/$ph_tax_text/o) { ## Text für UST
					if (($ustbetrag > 0.001) || ($h_ust_immer_anz > 0)) {
						$x = "Umsatzsteuer";
 						$_ =~ s/$ph_tax_text/$x/;
					} else {$_ =~ s/$ph_tax_text//;}
		    }
	#Kundenspezifischer Rabatt
		    if (/__$pf_myrabbetrag\__/o) { ## einschl. Umsatzsteuer
					if (($myrabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
						$sum = &fpf($myrabattbetrag);
						$_ =~ s/__$pf_myrabbetrag\__/$sum/;
					} else {$_ =~ s/__$pf_myrabbetrag\__//;}
		    }
	#Rabatt
		    if (/$ph_rabatt/o) { ## einschl. Umsatzsteuer
					if (($rabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
						$sum = &fpf($rabattbetrag);
						$_ =~ s/$ph_rabatt/$sum/;
					} else {$_ =~ s/$ph_rabatt//;}
		    }
		    if (/$ph_rabatt_text/o) { ## Text für Rabatt
					if (($rabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
						my $val = $h_RabattText || $RES{"$lng-TEXT012"};
						$_ =~ s/$ph_rabatt_text/$val/;
					} else {$_ =~ s/$ph_rabatt_text//;}
		    }
	#Mindermenge
		    if (/$ph_minder/o) { ## einschl Umsatzsteuer
					if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) { 
						$sum = &fpf($minderbetrag);
						$_ =~ s/$ph_minder/$sum/;
					} else {$_ =~ s/$ph_minder//;}
		    }
		    if (/$ph_minder_text/o) { ## Text für Mindermenge
					if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) {
						my $val = $h_MinderKText || $RES{"$lng-TEXT216"};
						$_ =~ s/$ph_minder_text/$val/;
					} else {$_ =~ s/$ph_minder_text//;}
		    }
	#Versand
		    if (/$ph_versand/o) { ## einschl Umsatzsteuer
				if(!$xmlbuffer) {					
					if (($versandbetrag > 0.001) || ($h_versandk_immer_anz > 0)) { 
						$sum = &fpf($versandbetrag);
						$_ =~ s/$ph_versand/$sum/;
					} else {$_ =~ s/$ph_versand//;}
				} else {
						$sum =sprintf("%.2f",$versandbetrag);
						$_ =~ s/$ph_versand/$sum/;
				}
		    }
		    if (/$ph_versand_text/o) { ## Text für Versand
					if (($versandbetrag > 0.001) || ($h_versandk_immer_anz > 0)) {
						my $val = $h_VersandKText || $RES{"$lng-TEXT011"};
						$_ =~ s/$ph_versand_text/$val/;
					} else {$_ =~ s/$ph_versand_text//;}
		    }
	#Zahlungsart ausgeben
		    if (/$ph_zahlungsart_betrag/o) { ## Zusatzkosten Zahlungsart
					if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { 
						$sum = &fpf($zahlkosten);
						$_ =~ s/$ph_zahlungsart_betrag/$sum/;
					} else {$_ =~ s/$ph_zahlungsart_betrag//;}
		    }
		    if (/$ph_zahlungsart_text/o) { ## Text für Zusatzkosten
				    my $x;
					if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { 
						if ($gzahlungsart_index > 0) {
						   $x = $zahlungstext[$gzahlungsart_index];
						}
					}
					$_ =~ s/$ph_zahlungsart_text/$x/;
		    }
	#Zonen Auswahl
			if (/$ph_zonen/o) {
			  if ($#lzorder > 0) {
				  my $t = qq {<FORM NAME="zonen" METHOD=POST ACTION="$script_home/iboshop.cgi?chgzone,$key"><SELECT NAME="zone" onChange='document.zonen.submit()'>};
						$t.="<OPTION VALUE=\"$unknown\">" . $RES{"$lng-TEXT121"} . "\n";
	 			  foreach my $z (@lzorder) { 
				 	 $t .= "<OPTION VALUE=\"$z\"";
					 if ($gzone_selected == $z) { $t .= " SELECTED "; }
					 $t .= ">${@LZ{$z}}[0]\n";
				  }
				  $t .= qq {</SELECT><noscript><INPUT TYPE=SUBMIT VALUE="$RES{"$lng-TEXT023"}"></noscript></FORM>};
				  $_ =~ s/$ph_zonen/$t/;
	  		  #falls nur eine oder keine Zone definiert ist
			  } else {$_ =~ s/$ph_zonen//};
			}

	#Zahlungsart Auswahl
		    if (/$ph_zahlungsart/o) {
# nur Anzeigen bei
# - mehr als eine Zahlungsart
# - eine Zahlungszone ist ausgewählt und es gibt mindestens eine Zone
 	 		    my @zonen = keys(%LZ);
				if ($#zahlungstext > 1) {
					my $t;
					my $x = qq {<FORM NAME="zahlungsart" METHOD=POST ACTION="$script_home/iboshop.cgi?chgzahl,$key"><SELECT NAME="zahlart" onChange='document.zahlungsart.submit()'>}
							 . "<OPTION VALUE=\"$unknown\">" . $RES{"$lng-TEXT121"} . "\n";
					my $y = qq {</SELECT><noscript><INPUT TYPE=SUBMIT VALUE="$RES{"$lng-TEXT023"}"></noscript></FORM>};
					if (($gzone_selected >= 0) && ($#zonen > 0) ) {
						my $found = 0;
						for (my $c = 1; $c <= $#zahlungstext; ++$c) {
#							plog "zahlungssystemid: $zahlungssystemid[$c] $#zahlungstext\n";
							for my $x (@{$PZ{$zahlungssystemid[$c]}})  {
#								plog "land: $x $gzone_selected\n";
								if ($x == $gzone_selected) {
									$t .= "<OPTION VALUE=\"$zahlungssystemid[$c]\"";
									if ($gzahlungsart_selected == $zahlungssystemid[$c] ) { $t .= " SELECTED "; }
									$t .= ">$zahlungstext[$c]\n";
									$found = 1;
								}
							}
						}
						if ($found) {
							$t = $x . $t .$y;
						}
					} elsif ($#zonen <= 0) {	# alle Zahlungsarten darstellen			    
						for (my $c = 1; $c <= $#zahlungstext; ++$c) { ## 0 ist keine Zahlungsart ausgewählt
							$t .= "<OPTION VALUE=\"$zahlungssystemid[$c]\"";
								if ($gzahlungsart_selected == $zahlungssystemid[$c]) { $t .= " SELECTED "; }
							$t .= ">$zahlungstext[$c]\n";
						}
						$t = $x . $t . $y;
				    } else { #nicht darstellen
					    $t = "";
					}
					$_ =~ s/$ph_zahlungsart/$t/;
				#falls nur eine Zahlungsart definiert ist
			    } else {$_ =~ s/$ph_zahlungsart/ /};
			}
		    if (/$ph_zahlunradio/o) {
			  if ($#zahlungstext > 1) {
				my $t = qq {<FORM NAME="zahlungradio" METHOD=POST ACTION="$$script_home/iboshop.cgi?chgzahl,$key">};
						for (my $c = 1; $c <= $#zahlungstext; ++$c) { ## 0 ist keine Zahlungsart ausgewählt
							$t .= qq {<INPUT TYPE="radio" NAME="zahlart" VALUE=\"$zahlungssystemid[$c]\" onClick='document.zahlungradio.submit()'};
								if ($gzahlungsart_selected == $zahlungssystemid[$c]) { $t .= " CHECKED "; }
							$t .= ">$zahlungstext[$c]<BR>\n";
						}
						$t .= qq {<noscript><INPUT TYPE=SUBMIT VALUE="$RES{"$lng-TEXT023"}"></noscript></FORM>};
#falls nur eine Zahlungsart definiert ist
				$_ =~ s/$ph_zahlunradio/$t/;
				} else {$_ =~ s/$ph_zahlungradio//};
			}
		    if (/$ph_totalcount/o) { $_ =~ s/$ph_totalcount/$count/; }
		    if (/$ph_server/o) { # nur fuer Bestellformular
					if ($secure != 1) {$repl = "$script_home\/iboshop.cgi?order,$key";}
					else { $repl = "$sec_script_home\/iboshop.cgi?order,$key,$secflag";}
					$_ =~ s|(http://)?$ph_server|$repl|;
		    }
		    if (/$ph_zusatz1/o) {
				if ($ccount{$ph_zusatz1}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_zusatz1};
				if (($i_itemcnt <= $#product_cnt) && (length($czusatz1[$i_itemcnt]) > 1)){
					  $_ =~ s/$ph_zusatz1/$czusatz1[$i_itemcnt]/; } 
				else {$_ =~ s/$ph_zusatz1//;}
		    }
		    if (/$ph_zusatz2/o) {
				if ($ccount{$ph_zusatz2}) {++$i_itemcnt;%ccount=();} ++$ccount{$ph_zusatz2};
				if (($i_itemcnt <= $#product_cnt) && (length($czusatz2[$i_itemcnt]) > 1)) {
					  $_ =~ s/$ph_zusatz2/$czusatz2[$i_itemcnt]/;} 
				else {$_ =~ s/$ph_zusatz2//;}
		    }
			foreach $i (@extitemname) {
			   if (/__$i\__/) {
						my $n = "cex$i";
#						plog "xxxx: @extitemname $i $icount{$i} $$n[$icount{$i}] $_ \n";
						if ($icount{$i} <= $#product_cnt)  {
							$_ =~ s/__$i\__/$$n[$icount{$i}]/; }
 						else {$_ =~ s/__$i\__//;}
						++$icount{$i};
			   }
		    }
		    foreach $i (@extitemexname) {
			   if (/__$i\__/) {
						my $n = "cex$i";
#						plog "xxxxex: @extitemexname $i $$n[$icount{$i}] $_ \n";
						if ($icount{$i} <= $#product_cnt)  {
							$_ =~ s/__$i\__/$$n[$icount{$i}]/; }
						else {$_ =~ s/__$i\__//;}
						++$icount{$i};
			   }
			}

			domacro($i_itemcnt,$#product_cnt); 

			$_ =~ s/__$pf_Kundennr\__/$my_kundennr/o;
			$_ =~ s/__$pf_mycatalog\__/$my_subcatid/o;


			## Aus Datenbasis, nicht aus Formular
			$_ =~ s|__$pm_name\__|$h_name|og;
			$_ =~ s|__$pm_zusatz\__|$h_zusatz|og;
			$_ =~ s|__$pm_logo\__|$h_logo|og;
			$_ =~ s|__$pm_url\__|$h_url|og;
			$_ =~ s|__$pm_imp\__|$h_impressum|og;

			my $t = sprintf("-%.2f%%",$my_rabatt);
			$_ =~ s|__$pf_myrabatt\__|$t|og;


			if (!$ismail) { ## für HTML-Seite / nicht für HTML-Mail
# Werte kommen für Mail aus %FORM

			    if (/$ph_delwk/) {$_ =~ s|$ph_delwk|<A HREF=\"$script_home/iboshop.cgi?delwk$CLD$key\">__wkloeschen__</A>|;}

#---------------------------------------------------------------------------------------
				$_ =~ s/__$pf_Vorname\__/$my_vorname/o;
				$_ =~ s/__$pf_Name\__/$my_name/o;
				$_ =~ s/__$pf_Firma\__/$my_firma/o;
				$_ =~ s/__$pf_Ort\__/$my_ort/o;
				$_ =~ s/__$pf_PLZ\__/$my_PLZ/o;
				$_ =~ s/__$pf_eMail\__/$my_email/o;
				$_ =~ s/__$pf_Strasse\__/$my_strasse/o;
				$_ =~ s/__$pf_Telefon\__/$my_tel/o;
				$_ =~ s/__$pf_Fax\__/$my_fax/o;
			}
   			if (/<option.*>(\w+)<\/op/i) { # Listbox
  					if ($my_LKZ eq $1) {
					   $_ = "<option selected>$my_LKZ</option>\n";
					}
					if ($my_anrede eq $1) {
					   $_ = "<option selected>$my_anrede</option>\n";
					}
			}

	 		if ((/__catalog__/) &&  ($called_by_cgi)) {
				$ebenerc_text="";
				if (($pgid > 9) && ($pgid < 1200000000)) { 
				#------- find referenced Pages ----------
					my ($i,$ip,$pg,$ppg);
					if (!$pgid) {$ppg = 0;}
					else {
						foreach $p (@ppagenr) {if ($p == $pgid) {$ip = $i;} ++$i;}
						$ppg = $parent_pagenr[$ip];
					} 
					$i = 0;
					foreach $p (@parent_pagenr) {
					if ($p == $ppg) {$iref_pages = $i;last;} ++$i;}
					ebenerec(0,$iref_pages,"",findlevel($ip)-1);
				} else {
					ebene0_ebenerec();
				}	
				$_ =~ s/__catalog__/$ebenerc_text/;
			}
			if ((/$ph_tab/o) && ($called_by_cgi)) {
				if ((!$tabcnt) || ($tabcnt <= $#page_tabs)) {
					my $tmp = printtab($tabcnt);
					$_ =~ s/$ph_tab/$tmp/;
					++$tabcnt;
				} else {$_ =~ s/$ph_tab//;}
		   }
		}
	   	if (length($buffername)) { ## für HTMLMAIL
			push(@$buffername,$_);
		} else {
			print $_;
		}
	}
}

# mehrfache Ausführung verhindern
$is_calculated = 0;
sub calculateInvoice {
	my $k=0; my $tax;
	my $discount =  $h_RabattSatz;

	# nur weiter, wenn erste Ausführung
	if ($is_calculated) { return; }
	$is_calculated = 1;

	$discount = 1 - $discount/100; 
	my $net = $h_ust_netto_preise; 	## Preise enthalten keine UST

	my %IDName =();
	@cdesc=();@chdesc=();@cstafm1=();@cstafm2=();@cstafm3=();@cstafp1=();@cstafp2=();@cstafp3=();@cstafp4=();
	@cergaenz1=();@cergaenz2=();@cergaenz3=();@cergaenz4=();@czusatztext=();

#	plog "+++++ CALCUALTE	Invoice\n";


	foreach $itid (@product_id) {
	   push(@cdesc,$PIDS_DESC{$itid});
	   push(@chdesc,$PIDS_HDESC{$itid});

	   push(@cstafm1,$PIDS_STAFM1{$itid});
	   push(@cstafm2,$PIDS_STAFM2{$itid});
	   push(@cstafm3,$PIDS_STAFM3{$itid});
	   push(@cstafm4,$PIDS_STAFM4{$itid});
	   push(@cstafp1,$PIDS_STAFP1{$itid});
	   push(@cstafp2,$PIDS_STAFP2{$itid});
	   push(@cstafp3,$PIDS_STAFP3{$itid});
	   push(@cstafp4,$PIDS_STAFP4{$itid});
	   push(@cergaenz1,$PIDS_ERGAENZ1{$itid});
	   push(@cergaenz2,$PIDS_ERGAENZ2{$itid});
	   push(@cergaenz3,$PIDS_ERGAENZ3{$itid});
	   push(@cergaenz4,$PIDS_ERGAENZ4{$itid});

 	   foreach $i (@extitemname) {
			my $n = "cex$i";
			my $m = "PIDE_$i";
		    push(@$n,$$m{$itid} || " ");
			$IDName{$i} = 1;
#			plog "$i $n $m $itid exitem $$m{$itid}\n";
	   }
 	   foreach $i (@extitemexname) {
		   my $n = "cex$i";
 		   my $m = "PIDE_$i";
		   if (!$IDName{$i}) {
			   push(@$n,$$m{$itid} || " ");
		   }
#		   plog "$i $n $m $itid exitemex $$m{$itid} \n";
	   }

		if  (($product_cnt[$k] >= extr($PIDS_STAFM4{$itid})) && (extr($PIDS_STAFM4{$itid}) > 0)) {
			push(@cprice,$PIDS_STAFP4{$itid});
		} else {
			if  (($product_cnt[$k] >= extr($PIDS_STAFM3{$itid})) && (extr($PIDS_STAFM3{$itid}) > 0)) {
				push(@cprice,$PIDS_STAFP3{$itid});
			} else {
				if  (($product_cnt[$k] >= extr($PIDS_STAFM2{$itid})) && (extr($PIDS_STAFM2{$itid}) > 0)) {
					push(@cprice,$PIDS_STAFP2{$itid});
				} else {
					if  (($product_cnt[$k] >= extr($PIDS_STAFM1{$itid})) && (extr($PIDS_STAFM1{$itid}) > 0)) {
						push(@cprice,$PIDS_STAFP1{$itid});
					} else { 
						push(@cprice,$PIDS_PRICE{$itid});
					}
				}
			}
		}
# Hauptartikel finden, falls Variante	   
	   my $artikel=$PIDS_SUBITEM{$itid}; ## ist es ein Subartikel
	   if (length($artikel) == 0) {$artikel = $itid;} ## keiner
	   push(@czusatztext,$PIDS_ZUSATZTEXT{$artikel}); ## Zusatztext für Mail

	   if ($PIDS_USTSATZ{$artikel} == 1) {$tax = "7.000000";}
	   elsif ($PIDS_USTSATZ{$artikel} == 2) {$tax = "1.500000";}
	   else {$tax = "16.000000";}
	   push(@custsatz,$tax);

	   if (($PIDS_LIST1{$artikel} ne '') && ($zusatz1_id[$k] >= 0))	{
			$liste = $LIDS_DESC{$PIDS_LIST1{$artikel}};
			my @listenelmente = split(/,/,$liste);
			# Artikelnummerergänzung
			my ($name,$zid) = split(/:/,$listenelmente[$zusatz1_id[$k]]);
			push(@czusatz1,$name);push(@czusatz1id,$zid);
	   } else {	push(@czusatz1," ");push(@czusatz1id,"");}
	   if (($PIDS_LIST2{$artikel} ne '') && ($zusatz2_id[$k] >= 0))	{
			$liste = $LIDS_DESC{$PIDS_LIST2{$artikel}};
			my @listenelmente = split(/,/,$liste);
			# Artikelnummerergänzung
			my ($name,$zid) = split(/:/,$listenelmente[$zusatz2_id[$k]]);
			push(@czusatz2,$name);push(@czusatz2id,$zid);
	   } else {	push(@czusatz2," ");push(@czusatz2id,"");}

	   $_ = pop(@cprice);
	   push(@cprice,$_); # evtl. Staffelpreis

	   $_ =~s/,/\./;                   ## Komma durch Punkt ersetzen
	   $_ =~ s/\D*(\d*\.\d*).*/$1/;    ## Text entfernen
	   if (defined &Callback::modify_int_price) {
	      $_ = Callback::modify_int_price($k,$#product_cnt);
	   }	
	   push(@compute_price,$_);
#	   plog "compute_price  ($itid): $_\n";

	   $cp_sumto += $_ * $product_cnt[$k];
#	   plog "cp_sumto ($itid): $cp_sumto\n";

	   if ($net > 0) {$cp_taxto += ($tax/100) * $_ * $product_cnt[$k];}
	   else {$cp_taxto += (1 - 100/($tax + 100)) * $_ * $product_cnt[$k];}

# Versandkosten je Artikel im Benutzerdefinierten Feld XSHIPPING 
	   $cp_shippingto +=  $cexXSHIPPING[$k] * $product_cnt[$k]; 

	   push(@cp_sum,$_ * $product_cnt[$k]);
	   ++$k;
	}
	$rabattbetrag = 0.0;
	$zwischensumme= $cp_sumto;

#	plog "+++++ test defined invoice_addpos\n";

	if (defined &Callback::invoice_addpos) {
#		plog "+++++ is defined invoice_addpos\n";
		&Callback::invoice_addpos("main::cp_sumto","main::cp_sumto_netto","main::cp_taxto",16.000000,$net);
	}

# Rabatt 
	if ($net > 0) { ## sind Nettopreise angegeben
		$cp_sumto_netto = $cp_sumto; 
		if ($cp_sumto_netto >= $h_RabattAb) {
			$rabattbetrag =	-$cp_sumto_netto * (1 - $discount);
			$cp_sumto_netto = $cp_sumto_netto * $discount;
			$cp_taxto = $cp_taxto * $discount;
			$rnetto  += $rabattbetrag;
			$rbrutto += $rabattbetrag * (16.000000 + 100) / 100;
		}
	} else {
		if ($cp_sumto >= $h_RabattAb) {
			$rabattbetrag =	-$cp_sumto * (1 - $discount);
			$cp_sumto = $cp_sumto * $discount;
			$cp_taxto = $cp_taxto * $discount;
			$rnetto = $rabattbetrag / (16.000000 + 100) * 100;
			$rbrutto = $rabattbetrag; 
		}
	}

#Kundenspezifischer Rabatt (separat ausweisen)
	if ($net > 0) { ## sind Nettopreise angegeben
		$gr = (1 - $my_rabatt/100); ## individual rabatt
		$myrabattbetrag =	-$cp_sumto_netto * (1 - $gr);
		$cp_sumto_netto = $cp_sumto_netto * $gr;
		$cp_taxto  = $cp_taxto * $gr;
		$rnetto  += $myrabattbetrag;
		$rbrutto += $myrabattbetrag * (16.000000 + 100) / 100;
	} else {
		$gr = (1 - $my_rabatt/100); ## individual rabatt
		$myrabattbetrag =	-$cp_sumto * (1 - $gr);
		$cp_sumto = $cp_sumto * $gr;
		$cp_taxto = $cp_taxto * $gr;
		$rnetto += $myrabattbetrag / (16.000000 + 100) * 100;
		$rbrutto += $myrabattbetrag;
	}

	# Versandkosten
	## Kundenspezifische Versandkosten
	if (defined $my_ivalue{XCSHIPPING}) { ## falls Feld definiert und nicht leer
	   if ($my_ivalue{XCSHIPPING} ne "") {
			$h_VersandKBetrag = $my_ivalue{XCSHIPPING};
	   }
	}
	if (($gzone_selected >= 0) && ($gzone_selected < $unknown)) {
		my $klassenliste = @{$LZ{$gzone_selected}}[1];
		my (@pairs) = split(":",$klassenliste);
		foreach $p (reverse(@pairs)) {
		   my ($klasse,$zuschlag) = split("-",$p);
		   if ($cp_shippingto >= $klasse) {
		     $versandbetrag = $zuschlag/100; last;
		   }
		}
#				$versandbetrag = @{$LZ{$gzone_selected}}[1];
	}
#	$versandbetrag += $h_VersandKBetrag + $cp_shippingto/100;
	if ($net > 0) { ## sind Nettopreise angegeben
		if (($zwischensumme > $h_VersandKBis) || ($cp_sumto == 0)) { $versandbetrag = 0.0 }
		$cp_sumto_netto += $versandbetrag;
		$cp_taxto += $versandbetrag * (16.000000/100); # 1.Steuersatz
		$vnetto = $versandbetrag;
		$vbrutto = $versandbetrag * (16.000000 + 100)  / 100;
	} else {   
		if (($zwischensumme > $h_VersandKBis) || ($cp_sumto == 0)) { $versandbetrag = 0.0 }
		$cp_sumto += $versandbetrag;
		$cp_taxto += $versandbetrag * (1 - 100/(16.000000 + 100)); # 1.Steuersatz
		$vbrutto = $versandbetrag;
		$vnetto = $versandbetrag / (16.000000 + 100)  * 100;
	}

	## Kundenspezifische Mindermenge
	if (defined $my_ivalue{XCSVMARKUP}) {
	   if ($my_ivalue{XCSVMARKUP} ne "") { ## falls Feld definiert und nicht leer
			$h_MinderKBetrag = $my_ivalue{XCSVMARKUP};
	   }
	}
	# Mindermenge
	if ($net > 0) { ## sind Nettopreise angegeben
		if (($zwischensumme > $h_MinderKBis) || ($cp_sumto == 0)) { $minderbetrag = 0.0 }
		else { $minderbetrag = $h_MinderKBetrag; }
 		$cp_sumto_netto += $minderbetrag;
		$cp_taxto += $minderbetrag * (16.000000/100); # 1.Steuersatz
		$mnetto = $minderbetrag;
		$mbrutto = $minderbetrag * (16.000000 + 100) / 100;
	} else {   
		if (($zwischensumme > $h_MinderKBis) || ($cp_sumto == 0)) { $minderbetrag = 0.0 }
		else { $minderbetrag = $h_MinderKBetrag; } 
		$cp_sumto += $minderbetrag;
		$cp_taxto += $minderbetrag * (1 - 100/(16.000000 + 100)); # 1.Steuersatz
		$mnetto = $minderbetrag / (16.000000 + 100) * 100;
		$mbrutto = $minderbetrag;
	}

	# variable Zahlungskosten
	$zahlkosten =  0;
	my $zahlart;
	# Falls nur eine Zahlungsart vorhanden ist
	if ($gzahlungsart_selected == $unknown) {$zahlart = 0;} else {
				$zahlart = $gzahlungsart_index;
	}
	## falls keine Zahlunskosten bis angegeben
	if ($zahlungskostenbis[$zahlart] == 0) {$zahlungskostenbis[$zahlart] = 999999999;}
	
    my $zonenadd;
	if (($gzone_selected >= 0) && ($gzone_selected < $unknown)) {
	  $zonenadd = @{$LZ{$gzone_selected}}[2];
	}

#	plog "D,zahlart:$gzahlungsart_selected $zahlart $zahlungstext[$zahlart] $zahlungssystemid[$zahlart]\n";

	if ($net > 0) { ## sind Nettopreise angegeben
		if ( ($zahlungskostenbis[$zahlart] < $zwischensumme) || ($cp_sumto_netto == 0)) {$zahlkosten =  0;}
		else { 
			   $zahlkosten = $zahlungskosten[$zahlart] + $zonenadd
			   + $zahlungsprozent[$zahlart] * $cp_sumto_netto/100;
			   $cp_taxto += $zahlkosten * (16.000000/100); # 1.Steuersatz
			   $cp_sumto_netto += $zahlkosten;
			   $znetto  = $zahlkosten;
			   $zbrutto = $zahlkosten * (16.000000 + 100) / 100;
		}
	} else {   
		if (($zahlungskostenbis[$zahlart] < $zwischensumme) || ($cp_sumto == 0)) {$zahlkosten =  0;}
		else { 
			   $zahlkosten = $zahlungskosten[$zahlart] + $zonenadd
		       + $zahlungsprozent[$zahlart] * $cp_sumto/100;
			   $cp_taxto += $zahlkosten * (1 - 100/(16.000000 + 100)); # 1.Steuersatz
			   $cp_sumto += $zahlkosten;
			   $znetto  = $zahlkosten / (16.000000 + 100) * 100;
			   $zbrutto = $zahlkosten;
		}
	}

	# Netto/Bruttosumme berechnen 
	if ($net > 0) { ## sind Nettopreise angegeben
		$cp_sumto = $cp_sumto_netto + $cp_taxto;
	} else { $cp_sumto_netto = $cp_sumto - $cp_taxto;}
	$ustbetrag =  $cp_taxto;
}

# label für Eintrag (optional)  
sub cart_form {
	my (@clines,$line,$label);
	
	if (!defined($_[0])) {
		$label = "form";
  		$input =~ s/$pf_KNr=\d+/$pf_KNr=/; ## Kreditkartennummer rausnehmen     
	} else {
		$label = $_[0];
	}

	my $cart="$temp_cart_dir/$key";
	open(CART, "<$cart"); 
	@clines = <CART>; close CART;
	my $i =0;
	my $k;
	my $found = 0;
	my $formdata = "$label$FD$input";

    foreach $line (@clines) {
 	    $line  =~ s/[\x00-\x1f]//g; ## CR,LF TBAS entfernen 
		## überschreiben
		if ($line =~ /^$label/) {
			$clines[$i] =$formdata;
			$found = 1;
		}
		++$i;
	}
	if (!$found) { ## neu eintragen
		push(@clines,$formdata);
	}
	## update cart
	open(CART, ">$cart") 
		||  &ack_sys_err("168 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@clines) {
 		   print CART "$line\n";
	}
	close(CART);
}

# Warenkrobdatei
# label für Eintrag (optional)
sub refresh_form {
	# Variablen aus Bestellformular wieder herstellen
	my $cart = $_[0];
	my $label;
	if (!defined($_[1])) {
		$label = "form";
	} else {
		$label = $_[1];
	}
#	plog "refresh_form: $cart $label\n";
	open(CART, "<$cart"); 
	my @clines = <CART>; close CART;
	foreach $line (@clines) {
#		plog "refresh_form: $line\n";
		if ($line =~ /^$label$FD(.*)/) {
			$input = $1;
			split_post_data();
		}
	}
}


### myorder ##########################################################################
# order products
sub myorder {

	plog "D,myorder $pgid $key\n";

#-------------------------------------------------------------------------------------------------
	require "Ibopay.pm";
	checkcallback();	

#-----------------------------------------------------------------------------------------------------	

	# für Log Ausgabe
	$log1 = "$args[1],$host,$acttime,$browser,$FORM{$pf_Anrede},$FORM{$pf_Vorname},$FORM{$pf_Name},$FORM{$pf_Firma},"
	. "$FORM{$pf_Strasse},$FORM{$pf_PLZ},$FORM{$pf_Ort},$FORM{$pf_eMail},"
	. "$FORM{$pf_Telefon},$FORM{$pf_Fax},$FORM{$pf_zahlung},$FORM{$pf_LKZ}";
	if ( $FORM{$pf_zahlung} eq "Bankeinzug") {
		$log1 .= ",$FORM{$pf_Konto},$FORM{$pf_BLZ}";
	} elsif ($FORM{$pf_zahlung} eq "KKarte") {
		$log1 .= ",$FORM{$pf_KNr},$FORM{$pf_KGesellschaft} $FORM{$pf_GMonat}/$FORM{$pf_GJahr}";
	} elsif ($FORM{$pf_zahlung} eq "KKarte-mpay24") {
		$log1 .= ",,$FORM{$pf_KGesellschaft}";
	} else {
		$log1 .= ",--,--";
	}
	foreach $i (@extusername) { ## benutzerdefinierte Felder
		$log1 .= ",$FORM{$i}";
	}

	my $mlinemsg;
	if ($#err_message >= 0) { 
		plog "E,$log1\n"; ## log abschliessen
		foreach $e (@err_message) {
		   $mlinemsg .= "<P>$e</P>\n";
		}
		message("$mlinemsg",$RES{"$lng-TEXT001"},$pimage[$PGIDS_PAGEINDEX{8}]);
	} else { 
		&do_order(); ## Return für Logfile
	}
}


sub do_order {

	#Warenkorbdaten auslesen
	get_cart();


	#Bestelldaten
	readCatalog("",$prodlist_sql,2);
    buildProduktArray();

	my $file = "$catalog_home/$h_cust_ack";
	my $zahlart;

	# Falls nur eine Zahlungsart vorhanden ist
	if ($gzahlungsart_selected == $unknown) {$zahlart = 1;}
	else {$zahlart = $gzahlungsart_index;}

	plog "D,$pgid,do_order $zahlungssystem[$zahlart] $mailtemplates[$zahlart]\n";

	if (length($mailtemplates[$zahlart]) > 3) {
		$file = $catalog_home .  "/" . $mailtemplates[$zahlart];
	}

	if ($file =~ /\.htm?/i)  { ##html-mail
		$gm_clines_html = 1;
	    push(@c_alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
		myshowcart($file,'','',"c_alines");

	} else {
		$gm_clines_html = 0;
		@c_alines =(); push(@c_alines,"\n"); ## Nach Subject eine Leerzeile
		open(C_ACK, "<$file") 
				||  &ack_sys_err("no mail template \"$file\" for customer found $zahlart"); 
		while (<C_ACK>) {
			push(@c_alines,$_);
		}
		close C_ACK;
	}

	$file = "$catalog_home/$h_merch_ack";
	if ( $file =~ /\.htm?/i)  { ##html-mail
		$gm_alines_html = 1;
	    push(@m_alines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
		myshowcart($file,'','',"m_alines");
	} else {
		$gm_alines_html = 0;
		@m_alines =(); push(@m_alines,"\n"); ## Nach Subject eine Leerzeile
		open(M_ACK, "<$file") 
				||  &ack_sys_err("no mail template for merchant found"); 
		while (<M_ACK>) {
			push(@m_alines,$_);
		}
		close M_ACK;
	}

	# optinale 2. Bestellmail für Händler # Format wie 1. Mail
	if (length($h_merch_ack2) > 1) {
		$file = "$catalog_home/$h_merch_ack2";
		if ( $file =~ /\.htm?/i)  { ##html-mail
			push(@m_a2lines,"MIME-Version: 1.0\nContent-Type: text/html;\n\n");
			myshowcart($file,'','',"m_a2lines");
		} else {
			@m_a2lines =(); push(@m_a2lines,"\n"); ## Nach Subject eine Leerzeile
			open(M_ACK, "<$file") 
					||  &ack_sys_err("no mail template for merchant found"); 
			while (<M_ACK>) {
				push(@m_a2lines,$_);
			}
			close M_ACK;
		}
	}
	
# xmldatei generieren 
  	if (length($h_bestelldaten_vorl)) {
		 my $xmlflag = 0;
		 ## ist es wirklich eine XML-Vorlage ?
		 if ($h_bestelldaten_vorl =~ /.xml$/) {$xmlflag = 1;}
	 	 myshowcart("$catalog_home/$h_bestelldaten_vorl",'','',"m_xmlalines",$xmlflag);
	}
	$log1 .= ",$h_id,$my_kundennr,$my_subcatid"; ## Ergänzungsfelder

	calculateInvoice(); ## falls bisher noch nich berechnet

	#__kundenname__
	$customername = $FORM{$pf_Anrede}." ".$FORM{$pf_Vorname}." ".$FORM{$pf_Name};

	#__kundendaten__
	$customer  = $FORM{$pf_Firma}."\n".$customername . "\n"; 
	$customer .= $FORM{$pf_Strasse} ."\n";
	$customer .= $FORM{$pf_LKZ}." ".$FORM{$pf_PLZ}." ".$FORM{$pf_Ort}."\n";
	$customer .= "eMail: ". $FORM{$pf_eMail}."\n";
    if ($FORM{$pf_Telefon}) {
		$customer .= "Tel.: ". $FORM{$pf_Telefon}."\n";
	}
    if ($FORM{$pf_Fax}) {
		$customer .= "Fax: ". $FORM{$pf_Fax}."\n";
	}
	my @article_list;
	my @raw_article_list;

	$sum=0; $count=0;
	# Text-Mail formatieren
	my $order = sprintf("%-12.12s %-30.30s %4.4s %12.12s %12.12s\n",$RES{"$lng-TEXT006"},$RES{"$lng-TEXT007"},$RES{"$lng-TEXT008"},$RES{"$lng-TEXT009"},$RES{"$lng-TEXT010"});
	for ($i=0; $i <= $#product_id;++$i) {
		my $z;
		# Listboxen	
		if (length($czusatz1[$i]) > 1) {$z =  " " . &rtb($czusatz1[$i]);}
		if (length($czusatz2[$i]) > 1) {$z .= " " . &rtb($czusatz2[$i]);}

		$z = "" if ("!HIDEPROPERTYTEXT!" > 0);
		my @myi =  &createcolumns($product_id[$i] . $czusatz1id[$i] . $czusatz2id[$i] . $z,12);

		# Falls gewünscht und vorhanden
		$zi=""; ## null setzen
		if ( "0"  && (length($czusatztext[$i]) > 2)) {
			$zi = " -- " . &rtb($czusatztext[$i]);}
		my @myb =  &createcolumns(&rtbbr($cdesc[$i]) . $zi,30);
#		my @myb =  &createcolumns(&retrans($cdesc[$i]) . $zi,30);
		my @mya =  &createcolumns($product_cnt[$i],4);
		my @mye =  &numbercolumns(&fpm($compute_price[$i]),12);
		my @myg =  &numbercolumns(&fpm($compute_price[$i]*$product_cnt[$i]),12);

		$log2 .= ",$raw_product_id[$i],$product_cnt[$i],$compute_price[$i]";

		#Bestellung in Order Liste abspeichern 

		my $artikel=$PIDS_SUBITEM{$product_id[$i]}; ## ist es ein Subartikel
	    if (length($artikel) == 0) {$artikel = $product_id[$i];} ## keiner

		$article_list[$i] = $artikel; 	
		$raw_article_list[$i] = $raw_product_id[$i];

#		plog "artikel: $artikel produkt_id: $product_id[$i]\n";


		$count += $product_cnt[$i];
		$followup  = 1; $lc = 0;
		while ($followup) {
			$followup  = 0;
			if ($#myi >= $lc) {
				$order .= sprintf "%-12.12s ",$myi[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%12.12s ","";}
			if ($#myb >= $lc) {
				$order .= sprintf "%-30.30s ",$myb[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%30.30s ","";}
			if ($#mya >= $lc) {
				$order .= sprintf "%4.4s ",$mya[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%4.4s ","";}
			if ($#mye >= $lc) {
				$order .= sprintf "%12.12s ",$mye[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%12.12s ","";}
			if ($#myg >= $lc) {
				$order .= sprintf "%12.12s",$myg[$lc]; $followup  = 1;
			} else {$order .=	sprintf "%12.12s","";}
			$order .=	sprintf("\n");
			++$lc;
		}
	}
	$order .= sprintf("%50s------------------------\n","");
	if (($zwischensumme > 0.001)) { 
		my @rb = &numbercolumns(&fpm($zwischensumme),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT018"},$rb[0]);
		if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}
		$order .= sprintf("%50s------------------------\n","");
	}
 	if (defined &Callback::invoice_addpos_mail) {
		my @extra = &Callback::invoice_addpos_mail();
		my @ek = &numbercolumns(&fpm($extra[0]),12);
		$order .= sprintf("%61.61s %-12.12s\n",$extra[1],$ek[0]);
		if ($ek[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ek[1]);}
	}
	if (($rabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
		my @rb = &numbercolumns(&fpm($rabattbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT012"},$rb[0]);
		if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}
	}
	if (($myrabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
		my @rb = &numbercolumns(&fpm($myrabattbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT220"},$rb[0]);
		if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}
	}
	if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) {
		my @vb = &numbercolumns(&fpm($minderbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT216"},$vb[0]);
		if ($vb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$vb[1]);}
	}
	if (($versandbetrag > 0.001) || ($h_versandk_immer_anz > 0)) {
		my @vb = &numbercolumns(&fpm($versandbetrag),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT011"},$vb[0]);
		if ($vb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$vb[1]);}
	}
	if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { 
		my @zk = &numbercolumns(&fpm($zahlkosten),12);
		$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT217"},$zk[0]);
		if ($zk[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$zk[1]);}
	}
 	if (defined &Callback::invoice_addpos_mail) {
		my @extra = &Callback::invoice_addpos_mail();
		my @ek = &numbercolumns(&fpm($extra[0]),12);
		$order .= sprintf("%61.61s %-12.12s\n",$extra[1],$ek[0]);
		if ($ek[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ek[1]);}
	}
 	$order .= sprintf("%50s------------------------\n","");
	my @rb = &numbercolumns(&fpm($cp_sumto_netto),12);
	$order .= sprintf("%61.61s %-12.12s\n",$RES{"$lng-TEXT219"},$rb[0]);
	if ($rb[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$rb[1]);}

	if (($ustbetrag > 0.001) || ($h_ust_immer_anz > 0)) { 
		my @ub = &numbercolumns(&fpm($ustbetrag),12);
		if (7.000000) {
			$order .= sprintf("%53.53s         %-12.12s\n",$RES{"$lng-TEXT014"},$ub[0]);
		} else {
			$order .= sprintf("%53.53s (%4.1f%%) %-12.12s\n",$RES{"$lng-TEXT013"},'16.000000',$ub[0]);
		}
		if ($ub[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$ub[1]);}
	}
	$order .= sprintf("%50s------------------------\n","");
	my @su = &numbercolumns(&fpm($cp_sumto),12);
	$order .= sprintf("%12.12s %-32.32s %3d %11s %-12.12s\n","",
				$RES{"$lng-TEXT214"},$count,$RES{"$lng-TEXT215"},$su[0]);
	if ($su[1]) {$order .= sprintf("%61.61s %-12.12s\n","",$su[1]);}
# Zahlungsart überprüfen
	#__zahlungsdaten__
	$invoice = $FORM{$pf_zahlung};
	if (($invoice eq "kostenlos") && ($cp_sumto > 1.0)) {
		plog "E,",$log1,$log2,"\n";
		message($RES{"$lng-TEXT015"},$RES{"$lng-TEXT014"},$pimage[$PGIDS_PAGEINDEX{8}]);
	}
	if ($invoice eq "Bankeinzug") {
		$_ = $FORM{$pf_Konto};
		if (/^\d{5,12}/) { $zerr=0;} else {$zerr=1;	}
		$_ = $FORM{$pf_BLZ};
	    if (/^\d{8,8}/) { } else {$zerr += 2;}
		if (($zerr) > 0) {	   
			plog "E,",$log1,$log2,"\n";
			message($RES{"$lng-TEXT017"},$RES{"$lng-TEXT014"},$pimage[$PGIDS_PAGEINDEX{8}]);
		}
		$invoice .= "\nBLZ:". $FORM{$pf_BLZ} ."\nKNR:". $FORM{$pf_Konto};
	}
	if ($invoice eq "KKarte") {
		if (!&TesteKarte($FORM{$pf_KNr},$FORM{$pf_KGesellschaft})) {
			plog "E,",$log1,$log2,"\n";
			message($RES{"$lng-TEXT019"},$RES{"$lng-TEXT014"},$pimage[$PGIDS_PAGEINDEX{8}]);
		}
		$invoice .= "\nKartenTyp:".$FORM{$pf_KGesellschaft}."\nKartennummer:". $FORM{$pf_KNr};
		$invoice .= "\nGültigkeit:" . $FORM{$pf_GMonat} ."/" . $FORM{$pf_GJahr};
	}

	$zahlungsdaten .= $invoice ."\n";
#email überprüfen
	if (!CheckEmail($FORM{$pf_eMail})) {
			plog "E,",$log1,$log2,"\n";
			message($RES{"$lng-TEXT021"},$RES{"$lng-TEXT014"},$pimage[$PGIDS_PAGEINDEX{8}]);
	}


	$sumto2dec = sprintf("%.2f",$cp_sumto); ## 2 Dezimalstellen

	plog "D, Order-Zahlungsart: $pgid $zahlungssystem[$gzahlungsart_index]\n";

    if(defined(&Callback::after_process_order_template)) {
		my $i;
		for ($i=0; $i <= $#m_xmlalines; ++$i) {
			## kein HTML sondern nur Text ausgeben (Jaeger)
			$m_xmlalines[$i] = subst_form_ident($m_xmlalines[$i],$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,0,$h_url,$h_impressum);
#			plog "D, $m_xmlalines[$i]\n"
		}
		&Callback::after_process_order_template("main::m_xmlalines",$temp_cart_dir);
	}


	if (!initpayment()) {return;};

#------------------------------------------------------------------------------------------------
	## Bestätigungsfenster

	message($RES{"$lng-TEXT004"},$RES{"$lng-TEXT003"},$template[$PGIDS_PAGEINDEX{8}],1);

	## Kunde eintragen, wenn nicht angemeldet
	if (!length($my_kundennr) && ("0.000000")) {
		require "Ibouser.pm";
		$my_kundennr = writeUser(); # Werte aus Formular eintragen
	}

	# für Identifier __transactionid__
	$FORM{'transactionid'} = $rawkey;

	my $c_mailtext;
	foreach $ln (@c_alines) {
		$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_clines_html,$h_url,$h_impressum);
		$c_mailtext .= $ln;
	}
	mailto($FORM{$pf_eMail},$h_emailreply,$c_mailtext,$h_csubj,$h_emailreply);

	my $m_mailtext;	
	foreach $ln (@m_alines) {
		$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_alines_html,$h_url,$h_impressum);
		$m_mailtext .= $ln;
	}
	mailto($h_email,$FORM{$pf_eMail},$m_mailtext,$h_msubj,$h_emailreply);
	
	$m_mailtext = "";
	# optinale 2. Bestellmail für Händler
	if (length($h_merch_ack2) > 1) {
		foreach $ln (@m_a2lines) {
			$ln = subst_form_ident($ln,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,$gm_alines_html,$h_url,$h_impressum);
			$m_mailtext .= $ln;
		}
		mailto($h_email2,$FORM{$pf_eMail},$m_mailtext,$h_msubj,$h_emailreply);
	}

# xmldatei generieren
	my $xmlstring;
	if (length($h_bestelldaten_vorl)) {
		$xmlstring = join('',@m_xmlalines);
		$xmlstring = subst_form_ident($xmlstring,$order,$customername,$customer,$zahlungsdaten,$h_name,$h_zusatz,1,$h_url,$h_impressum);
		$xmlstring =~s/,/\\,/g; ## Komma durch Quote Komma ersetzen
		$xmlstring =~s/\n//g;   ## Zeilenumbrueche raus
	}
	$xmlstring = ",$xmlstring";   ## Komma als Trennzeichen

    ## Benutzer mit Vornmane test/Test
	my $testmode = 0;
	if ($FORM{$pf_Vorname} =~ /^test/i) {
		$testmode  = 1;
	}

## um weitere Felder für logdatei zu finden alle bekannten Felder loeschen 
	undef $FORM{$pf_Anrede};	undef $FORM{$pf_Vorname};	undef $FORM{$pf_Name};
	undef $FORM{$pf_Firma};	undef $FORM{$pf_Strasse};	undef $FORM{$pf_PLZ};
	undef $FORM{$pf_Ort};     undef $FORM{$pf_eMail};	undef $FORM{$pf_Telefon};
	undef $FORM{$pf_Fax}; 	undef $FORM{$pf_zahlung};	undef $FORM{$pf_LKZ};
	undef $FORM{$pf_Konto};   undef $FORM{$pf_BLZ}; 	undef $FORM{$pf_KNr};
	undef $FORM{$pf_KGesellschaft}; undef $FORM{$pf_GMonat}; undef $FORM{$pf_GJahr};
	undef $FORM{'send'};
	foreach $i (@extusername) { ## benutzerdefinierte Felder
		undef $FORM{$i};
	}
	my $k = 0;
	my $zusatz;
	foreach $k (keys(%FORM)) { ## nur unbekannte Felder
		if ((length($FORM{$k})>0) && ($k !~ /_required/i)) {
			$zusatz .= "|$k = " . rtb($FORM{$k}) . "|";
			$zusatz =~tr/\n\r/  /;  ## CR LF entfernen
		}
	}
	$log1 .= ",";
	if (length($zusatz) > 0) { $log1 .= "$zusatz"; }



	## für Favoritenliste
#	foreach $i (@extusername) {
#		plog "++++++$i:" . $my_ivalue{$i} . "\n";
#	}

	## NOFAVORDER =  Bestellung nicht als Favoriten merken
	my $favorder = 1;
	if ($my_ivalue{'NOFAVORDER'} > 0) {$favorder = 0;} 

	## Bestellung speichern
	my $orderIndex = logOrder($my_kundennr,$h_id,get_subcat(),$key);

	#vollständigen LOG ausgeben
	if ("0" > 0) {plog "X,",&xcode($log1 . "," . $orderIndex . $xmlstring . $log2),"\n";}
	else {plog "I,",$log1 . "," . $orderIndex . $xmlstring . $log2,"\n";}


	$input =""; ## Globale Variable
	for ($i=0; $i <= $#product_id;++$i) {
		$input .= "$article_list[$i]=1&"; ## für ESD merken    
		if ($favorder) {
			writeOrder($my_kundennr,$article_list[$i],$h_id,get_subcat());
		}
		## Artiklel der Bestellung speichern
		logOrderItem($raw_article_list[$i],$key,$product_cnt[$i],$compute_price[$i],$orderIndex);

		if (!$testmode ) { ## Vorname enthält test
			foreach my $ex (@extitemname) {
				if ($ex eq "LBSAUTO") { ## Lagerstand updaten
					update_item($ex,-$product_cnt[$i],$raw_article_list[$i],$t_item,1); 
				}
			}
			foreach my $ex (@extsitemname) { ## Varianten
				if ($ex eq "LBSAUTO") { ## Lagerstand updaten
					update_item($ex,-$product_cnt[$i],$raw_article_list[$i],$t_sitm,1); 
				}
			}
		}
		
	}
	# Merken welche Artikel gekauft wurden
	foreach my $ex (@extitemname) {
		if ($ex eq "ESDFILE") { ## ESD gewünscht 
			cart_put_formvars("pay");
		}
	}
	my $i = $my_ivalue{'XCCLEAR'};
#	plog "++++++|$i|\n";
	if ($my_ivalue{'XCCLEAR'}) {
		mydelwk(1);  ## Warenkorb löschen
	}
	killOldCarts();
}


sub subst_form_ident {
	my  $ln = $_[0];
	my $order        = $_[1];
	my $customername = $_[2];
	my $customer	 = $_[3];
	my $zahlungsdaten= $_[4];
	my $h_name=        $_[5];
	my $h_zusatz=      $_[6];
	my $html_flag=	   $_[7];
	my $h_url		 = $_[8];
	my $h_impressum	 = $_[9];

	if (!$html_flag) { $h_name = rtb($h_name); $h_zusatz = rtb($h_zusatz);
		 $h_impressum = rtb($h_impressum); }
	else {$order =~ s/\n/<br>/g; $customername =~ s/\n/<br>/g;
		 $customer =~ s/\n/<br>/g; $zahlungsdaten=~ s/\n/<br>/g;  } 
	$_ = $ln;
	if (/__kundenname__/)  { $ln =~s/__kundenname__/$customername/; } 
	if (/__kundendaten__/) { $ln =~s/__kundendaten__/$customer/;  }
	if (/__zahlungsdaten__/) { $ln =~s/__zahlungsdaten__/$zahlungsdaten/; }
	if (/__bestellung__/) { $ln =~s/__bestellung__/$order/;}
	if (/__$pm_name\__/) {$ln =~s/__$pm_name\__/$h_name/;}
	if (/__$pm_url\__/) {$ln =~s/__$pm_url\__/$h_url/;}
	if (/__$pm_zusatz\__/) {$ln =~s/__$pm_zusatz\__/$h_zusatz/;}
	if (/__$pm_impressum\__/) {$ln =~s/__$pm_impressum\__/$h_impressum/;}
	if (!$html_flag) { # für Textmails
		$ln =~  s/__([A-Za-z0-9]+)__/$FORM{$1}/g; ## uebrige identifier
	} else { # nach utf-8
		## siehe perlfaq4.html How-do-I-expand-function-calls-in-a-string-
		$ln =~  s/__([A-Za-z0-9]+)__/@{[trans3($FORM{$1})]}/g;
	}
	return $ln;
}

#@zahlungstext      = ("Nachnahme + DM 24,95","Kreditkarte 2%", "Vorkasse gebührenfrei");
#@zahlungsprozent   = (0.0,2.5,0.0);
#@zahlungskosten    = (24.95,0.0,0.0);
#@zahlungstemplates = (as,sas,asa,ass);
#@mailtemplates = (as,sas,asa,ass);
#@zahlungssystem = (0,sas,asa,ass);
#@zahlungssystemid = (0,3,6,7);
#{"paybox",7711}, Basic 
#{"paybox",7712}, Standard
#{"cybercash POSH",3787},
#{"paysafecard",7844}, Testbetrieb
#{"paysafecard",7845},
#{"iclear",4389},
#{"mpay24",5382},
#{"saferpay,9228},
#{"worldpay,2202}
#{"",0}

sub cart_zahl {
	my $k = $_[0];  ## zahlungsindex
#	plog "write zahl |$key|" . $FD . $k . "\n";
	$gzahlungsart_selected = $k;
	my $zahlline;
	my @culines;
    $zahlline = "zahl" . $FD . $k . "\n";
	$cart=$temp_cart_dir . "/" . $key;
	open(CART, "<$cart") 
	  || (open(CART, ">$cart") && chmod(0666,$cart))
	  || mkdir ($temp_cart_dir,0x1ff) 
	  || (open(CART, ">$cart") && chmod(0666,$cart))
	  || &ack_sys_err("63 $cart can't create cart in directory. $script_home/$temp_cart_dir $!\n"); 
	my $zahlfound = 0;
	while (<CART>) {
		if (/^zahl/) {
			$zahlfound = 1;
			$_ = $zahlline;
		}
		push(@culines,$_);
	}
	if (!$zahlfound) {
		push(@culines,$zahlline);
	} 
	close CART;

	## update cart
	open(CART, ">$cart") 
		||  &ack_sys_err("64 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@culines) {
		   print CART "$line";
	}
	close(CART);
}



####chgzahl##########################################################
# Zahlungsart wir geändert
# 
sub mychgzahl {
	cart_zahl($FORM{'zahlart'});
	myshowcart(6);   
}




sub cart_zone {
	my $k = $_[0];  ## zahlungsindex
#	plog "write zone |$key|" . $FD . $k . "\n";
	$gzone_selected = $k;
	my $zoneline;
	my @culines;
    my $zoneline = "zone" . $FD . $k . "\n";
	$cart=$temp_cart_dir . "/" . $key;
	open(CART, "<$cart") 
	  || (open(CART, ">$cart") && chmod(0666,$cart))
	  || mkdir ($temp_cart_dir,0x1ff) 
	  || (open(CART, ">$cart") && chmod(0666,$cart))
	  || &ack_sys_err("63 $cart can't create cart in directory. $script_home/$temp_cart_dir $!\n"); 
	my $zonefound = 0;
	while (<CART>) {
		if (/^zone/) {
			$zonefound = 1;
			$_ = $zoneline;
		}
		push(@culines,$_);
	}
	if (!$zonefound) {
		push(@culines,$zoneline);
	} 
	close CART;

	## update cart
	open(CART, ">$cart") 
		||  &ack_sys_err("64 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@culines) {
		   print CART "$line";
	}
	close(CART);
}


sub mychgzone {
	cart_zone($FORM{'zone'});
	cart_zahl($unknown); ## Zahlart ist jetzt wieder undefiniert
	myshowcart(6);   
}




##############################################################################
sub killOldCarts() {

	my $sPath = $temp_cart_dir; 			## rel. Pfad zum Warenkorb
											## ausgehend von 	
	my $sFileName = "";						## Name der aktuell geprüften Datei
	my @aAttr = ();							## Zwischenspeicher fuer Fileattribute
	my $lLastMod = 0;						## Zeitstempel der letzten Dateiänderung
	my $lifetime = (14*24*60*60);
	if (!$lifetime) {return;}               ## bei 0 Funktion aus 
	my $lLimitTime = time() - $lifetime;
							
	opendir(FILES,"$sPath") || print "\nKonnte Verzeichnis $sPath nicht oeffnen !\n";

	while ($sFileName = readdir(FILES)) {
		$_ = $sFileName;

		# Der Dateiname sollte nur aus Ziffern, und min. 
		# aus 6 Zeichen bestehen

		if (/\d{6}\d*/) {

			@aAttr = stat "$sPath/$sFileName";
			$lLastMod = @aAttr[10]; ## modification Timestamp

			# Auftragsdatei loeschen, sofern definierte Frist abgelaufen ist
			if ($lLastMod < $lLimitTime) {
				plog "A,killcart,$sPath/$sFileName\n";						
				unlink "$sPath/$sFileName";
			}
		}	
	}
	closedir(FILES);
}


### mylogin ##########################################################################
# login as user
sub mylogin {
	show(dologin());
}

sub dologin {
	my $user = trans3($FORM{'user'});
	my $pass = trans3($FORM{'pass'});
	require "Ibodata.pm"; readUser($user);
	my $k = 0;
	my $pfound = 0;
	my $hfound = 0;
	get_cart();
	foreach $lin (@u_login) {
		plog "login $user $FORM{'user'} $u_haendlerid[$k] $h_id pass: $pass $u_passwd[$k]\n";
		if ($lin eq $user) {
			if ($pass eq $u_passwd[$k]) { $pfound  = 1;
				if ( ($h_id == $u_haendlerid[$k]) || ($u_haendlerid[$k] == -1) ) 
				{ ## händler muss passen oder -1 sein oder user nicht angemeldet
					$hfound =1; last;
				}
			}
		}
		++$k;
	}
	plog "login cart user $FORM{'user'} $hfound $pfound\n";
	if (($pfound) && ($hfound)) {
		cart_user($k);
		if ($called_by_cgi) {
			if ( (!$do_not_print_content) && isuserallowed($u_login[$k]) ) {
				print "Content-type: text/html\n";
				print "Set-Cookie: SHOPPILOT_USERID=$u_login[$k]; path=/; expires=Sunday, 29 Sep 2013 16:00:00 GMT\n";
				$do_not_print_content = 1;
			}
		} # ok
		$gsubcat_selected = $my_subcatid;
		return 1;
	} else {
	    # fehler
		if (!$pfound) {
			plog "D, ungültiges Login: $user angeg. Passwort: $pass\n"; 
		} else {
			plog "D, Login falscher Händler: $user , zugeordneter Händler:$h_id gewünschter: $u_haendlerid[0]\n"; 
		}
		cart_user(-1);
		return 2;	
   }
}

sub cart_haendler {
	my $h = $_[0];  ## haendlerid
	my @chlines;
	require "Ibodata.pm"; readHaendler($h);
    $merchline ="merc" .
				"$FD$h_id" .
				"$FD$h_email" .
				"$FD$h_emailreply" .
				"$FD$h_merch_ack" .
				"$FD$h_cust_ack" .
				"$FD$h_logo" .
				"$FD$h_name" .
				"$FD$h_url" .
				"$FD$h_zusatz" .
				"$FD$h_csubj" .
				"$FD$h_msubj" .
				"$FD$h_standard" .
				"$FD$h_subcatid" .
				"$FD$h_impressum" .
				"$FD$h_impdatei" .
				"$FD$h_rabatt_immer_anz" .
				"$FD$h_RabattText" .
				"$FD$h_RabattSatz" .
				"$FD$h_RabattAb" .
				"$FD$h_versandk_immer_anz" .
				"$FD$h_VersandKBetrag" .
				"$FD$h_VersandKText" .
				"$FD$h_VersandKBis" .
				"$FD$h_minderk_immer_anz" .
				"$FD$h_MinderKBetrag" .
				"$FD$h_MinderKText" .
				"$FD$h_MinderKBis" .
				"$FD$h_zahlungsk_immer_anz" .
				"$FD$h_bestelldaten_vorl" .
				"$FD$h_ust_immer_anz" .
				"$FD$h_ust_netto_preise" .
				"$FD$h_email2" .
				"$FD$h_merch_ack2" .
				"$FD$h_formemail\n"; 

	$cart=$temp_cart_dir . "/" . $key;

	plog "D,cart_haendler $merchline";

	open(CART, "<$cart") 
	  || open(CART, ">$cart")
	  || mkdir ($temp_cart_dir,0x1ff) 
	  || open(CART, ">$cart") 
	  || &ack_sys_err("65 $cart can't create cart in directory. $script_home/$temp_cart_dir $!\n"); 
	my $haendlerfound = 0;
	while (<CART>) {
		if (/^merc/) {
			$haendlerfound = 1;
			$_ = $merchline;
		}
		push(@chlines,$_);
	}
	if (!$haendlerfound) {
		push(@chlines,$merchline);
	} 
	close CART;

	## update cart
	open(CART, ">$cart") 
		||  &ack_sys_err("68 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@chlines) {
		   print CART "$line";
	}
	close(CART);
}

#
# k== 0 User das erstemal in den WK oder Userdaten aktualisieren
# k==-1 leeren User eintragen
sub cart_user {
	my $k = $_[0];  ## userindex
	my $userline;
	my @culines;
#	plog "ZAHLUNGSART $ZAHLUNGSART[0]\n";
	if ($k == -1) {
		 $userline = "user" .
				"$FD$FD$FD$FD" .
				"$FD$FD$FD$FD".
				"$FD$FD$FD$FD" .
				"$FD$FD$FD$FD" .
				"$FD$FD\n";
				$my_anrede=  "";
				$my_vorname= "";
				$my_name =	 "";
				$my_firma =  "";
				cart_zahl($unknown);
	} else { 
		 $userline = "user" .
				"$FD$u_anrede[$k]$FD$u_vorname[$k]$FD$u_name[$k]$FD$u_firma[$k]" .
				"$FD$u_ort[$k]$FD$u_PLZ[$k]$FD$u_strasse[$k]$FD$u_email[$k]".
				"$FD$u_tel[$k]$FD$u_fax[$k]$FD$u_LKZ[$k]$FD$u_login[$k]" .
				"$FD$u_passwd[$k]$FD$u_rabatt[$k]$FD$u_haendlerid[$k]$FD$u_subcatid[$k]" .
				"$FD$u_kundennr[$k]$FD$u_pfaktor[$k]";
#				plog "-------@extusername\n";
				foreach $i (@extusername) {
					$userline .= $FD . $$i[$k];
					$my_ivalue{$i} = $$i[$k];
#					plog "-------$userline\n";
				}
				$userline .= "\n";

				$my_anrede=  $u_anrede[$k];
				$my_vorname= $u_vorname[$k];
				$my_name =	$u_name[$k];
				$my_firma = $u_firma[$k];
				$my_ort = $u_ort[$k];
				$my_PLZ = $u_PLZ[$k];
				$my_strasse= $u_strasse[$k];
				$my_email =  $u_email[$k];
				$my_tel =	$u_tel[$k];
				$my_fax =	$u_fax[$k];
				$my_LKZ =	$u_LKZ[$k];
				$my_login = $u_login[$k];
				$my_passwd =$u_passwd[$k];
				$my_rabatt =$u_rabatt[$k];
				$my_haendlerid = $u_haendlerid[$k];
				$my_subcatid = $u_subcatid[$k];
				$my_kundennr = $u_kundennr[$k];
				$u_pfaktor[$k] =~ s/,/\./; # evtl Komma entfernen
				$my_pfaktor =  $u_pfaktor[$k];
# Falls Zahlungsart als benutzerdefiniertes Feld vorhanden
				if (length($ZAHLUNGSART[0])) {cart_zahl($ZAHLUNGSART[0]);}
				else {cart_zahl($unknown);}
				if (length($LIEFERZONE[0])) {cart_zone($LIEFERZONE[0]);}
				else {cart_zone($unknown);}
	}
	$cart=$temp_cart_dir . "/" . $key;
	open(CART, "<$cart") 
	  || open(CART, ">$cart")
	  || mkdir ($temp_cart_dir,0x1ff) 
	  || open(CART, ">$cart") 
	  || &ack_sys_err("65 $cart can't create cart in directory. $script_home/$temp_cart_dir $!\n"); 
	my $userfound = 0;
	while (<CART>) {
		if (/^user/) {
			$userfound = 1; 
# falsches Login eines schon eingetragenen Users
# soll Usereintrag im Warenkorb nicht verändern.
			if ($k == -1) {
			  close CART; 
			  return;
			}
			$_ = $userline;
		}
		push(@culines,$_);
	}
	if (!$userfound) {
		push(@culines,$userline);
	} 
	close CART;

	require Ibouser;
	if (get_user_flag("XCSTORE")) {
		push(@culines,restore_cart_data($u_login[$k],$key,));
	}

	## update cart
	open(CART, ">$cart") 
		||  &ack_sys_err("68 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@culines) {
		   print CART "$line";
	}
	close CART;
}


### mychgcart ##########################################################################
# change produkt count in cart
sub mychgcart {
    my @cclines;
	my @newlines;
    $cart=$temp_cart_dir . "/" . $key;
	open(CART, "<$cart") 
    || open(CART, ">$cart") 
    || &ack_sys_err("67 $cart doesn't exist $!\n"); 
	@cclines = <CART>; close CART;

	## increment count of existing Produkts
    foreach $line (@cclines) {
      @token = split( /$FD/, $line);
	  if ($token[0] eq "ord0") {
		  $x = $FORM{'$prod'};
	#	  plog "mmmm $prod -- $x -- $line\n";
		  if ($token[1] eq $prod) { ## produkt gefunden
			   $token[2]= $FORM{"$prod"};## Anzahl

			   if ($FORM{"$prod"} > 0) {
				  # Gutscheine nur einmal in den WK
				  if ($prod =~ "^$KZGS") {$token[2] = 1;}
				  $line = "ord0$FD$token[1]$FD$token[2]$FD$token[3]\n";
	 			  push(@newlines,$line);
			   }
		  } else { ## nicht betroffen
			   push(@newlines,$line); }
	  } else { ## nicht betroffen
			   push(@newlines,$line); }
	}

	## update cart
    open(CART, ">$cart") 
		||  &ack_sys_err("68 $cart doesn't exist and I can`t create it $!\n"); 
        foreach $line (@newlines) {
		   print CART "$line";
		}
	close(CART);
	undef ($cart_prod_count); ## wk soll neu gelesen werden
	myshowcart(6);   
}


### mydelwk ##########################################################################
# loesche Warenkorbinhalt, aber andere Infos erhalten
sub mydelwk {
	my $silent = $_[0];

	my @pclines;
    $cart=$temp_cart_dir . "/" . $key;
	open(CART, "<$cart"); 
	while (<CART>) {
		push(@pclines,$_);
	}
	close CART;
    open(CART, ">$cart"); 
	foreach $line (@pclines) {
 		@token = split( /$FD/, $line);
		if ($token[0] ne "ord0") {
		   print CART "$line";
		}
 	}
	close(CART);
#	plog "xxxx $cart loeschen\n";
	undef ($cart_prod_count); ## wk soll neu gelesen werden
	if (!$silent) {
		myshowcart(6);   
	}   
}


### myplacecart ##########################################################################
# place produkt into cart
sub myplacecart {
    my @pclines;
	my (@pccount,@pcid);
	my $testitemvalid = 0;

    $cart=$temp_cart_dir . "/" . $key;
	open(CART, "<$cart") 
	  || open(CART, ">$cart")
	  || mkdir ($temp_cart_dir,0x1ff) 
	  || open(CART, ">$cart") 
	  || &ack_sys_err("65 $cart can't create cart in directory. $script_home/$temp_cart_dir $!\n"); 
	while (<CART>) {
		push(@pclines,$_);
	}
	close CART;

#	plog "+++++-myplacecart $prod $FORM{'directItem'}, $FORM{'directCount'}\n";


	my $updates=0; my $k=0;

	if (length($prod)) { # Ein Artikel über GET
 		## increment count of existing Produkts
		$testitemvalid = 1;
		$prod =~ s/(.+):(\d+)$/$1/; ## Anzahl nach dem : 
		push(@pccount,$2);
		push(@pcid,$prod);
	}

	## über Form abgeschickt / Direkteingabe
	if ($FORM{'directItem'}) {
		$testitemvalid = 1;
	    $prod = $FORM{'directItem'};
		$prod =~s/ $//; ## Leerzeichen am Ende entfernen
		$count= $FORM{'directCount'};
#		plog "--- $prod , $count\n";
		if ($count <= 0) {$count  = 1;} # default
		push(@pccount,$count);
		push(@pcid,$prod);
	}
	elsif ($ENV{'REQUEST_METHOD'} eq 'POST') { # multiplacecart ueber FORM

#       a__$xarticle   Anzahl
#		l1__$xarticle  Eigenschaft 1 als Index (0-n)
#		l2__$xarticle  dito Eigenschaft 2
#       v__$xarticle   Variantenartikelnummer
 
		my ($mykey,$myvalue);

		while (($mykey,$myvalue) = each %FORM) {
			if ($mykey =~ /^a__/) {
				if (($myvalue > 0)  && ($mykey =~s/^a__//)) { ##nur bei positiver Anzahl 
					push(@pccount,$myvalue);
					push(@pcid,$mykey);
				}
			}
		}
		my $i = 0;
		foreach my $art (@pcid) {
			while (($mykey,$myvalue) = each %FORM) {
#				plog "1: $art $mykey,$myvalue\n";
				my ($pat) = split(":",$art);
				if ($mykey =~ /^l1__$pat/) {
					$pcid[$i] = $pcid[$i] . ":$myvalue";
#					plog "1 $pcid[$i] $mykey,$myvalue\n";
				}
				if ($mykey =~ /^l2__$pat/) {
					$pcid[$i] = $pcid[$i] . ":$myvalue";
#					plog "2 $pcid[$i] $mykey,$myvalue\n";
				}
			}
			++$i;
		}
		while (($mykey,$myvalue) = each %FORM) {
			if ($mykey =~ /^v__/) {
				if ((length($myvalue))  && ($mykey =~s/^v__//)) { ##nur bei positiver Anzahl
					my $i = 0;
					# Hauptartikel steht an erster Position
					my ($art,$a1,$a2) = split(":",$pcid[0]);
					$pcid[0] = $myvalue; 
					if (length($a1)) {
						$pcid[0] .= ":$a1";
						if (length($a2)) {$pcid[0] .= ":$a2";}
					}
				}
			}
		}

	} 
#	plog "---@pcid\n";

	if ($testitemvalid) { ## ist Artikel vorhanden ?
		require "Ibodata.pm";
#		plog "--1 $prod , $count $PIDS_DESC{$prod}\n";
		my $collbs;
		foreach my $ex (@extitemname) {
			if ($ex eq "LBSAUTO") { ## Lagerstand 
			$collbs = $ex; }
		}
		my $scollbs;
		foreach my $ex (@extsitemname) {
			if ($ex eq "LBSAUTO") { ## Lagerstand Variante
			$scollbs = $ex; }
		}

		$prod = is_item_valid($prod,$collbs,$scollbs);

		if (!length($prod)) {# nicht gefunden, weiter
			myshowcart(6);   
			return;   
		}
	}
    
	my @found_incart;
	for(my $k=0; $k<=$#pcid; ++$k) {
		$found_incart[$k] = 0;
	}		

 	foreach $line (@pclines) {
 		@token = split( /$FD/, $line);
		if ($token[0] eq "ord0") {
		  my $i = 0;
		  foreach $prod (@pcid) {	
			 if ($token[1] eq $prod) {
 		     # Gutscheine nur einmal in den WK
			 if ($prod =~ "^$KZGS") {$token[2] = 1;} 
			 else { $token[2] += $pccount[$i]; }
			 $found_incart[$i] = 1;last;}
			 ++$i;
		  }
	      if ($found_incart[$i] > 0) {
			   $pclines[$k] = "ord0$FD$token[1]$FD$token[2]\n";
		  }
		}
		++$k;
 	}
	
    my $i = 0;
    foreach $prod (@pcid) {	
		if (!$found_incart[$i]) {
 		     # Gutscheine nur einmal in den WK
			 if ($prod =~ "^$KZGS") {$pccount[$i] = 1;} 
		     push(@pclines,"ord0$FD$pcid[$i]$FD$pccount[$i]\n");
		}
		++$i;
	}

	## update cart
    open(CART, ">$cart") 
			||  &ack_sys_err("68 $cart doesn't exist and I can`t create it $!\n"); 
            foreach $line (@pclines) {
			   print CART "$line";
			}
	close(CART);

	undef ($cart_prod_count); ## wk soll neu gelesen werden
	# bei Direkteingabe, Warenkorb immer anzeigen
	if ((0) && (!defined($FORM{'directItem'}))) {
		$prod = $poffs; ## Artikeloffset bei Fortsetzungsseiten
		# sonderbehandlung für Suchergebnis
		if ($pgid =~ /search/) {
		  $pgid =~ s/^search//;
#		  plog "PLACECART: $pgid\n";
		  search();
		} else {
		  show($pgid);
		}
	}
	else {	myshowcart(6); }   
}

##See ANSI/ISO/IEC 7812-1-1993 Identification of Issuers - Part 1: Numbering System.
#check credit card length, prefix and checkdigit
sub TesteKarte {
	my $card_num  = $_[0];	my $card_type = $_[1];
	if ($card_num eq "") {return 0;} $card_num =~ tr/0-9 -/0-9/d;  ##Remove spaces and dashes.
	if ($card_num =~ /\D{1,}?/) { return 0;} ##Check for any other non-digits
	my $card_len = length($card_num);
	unless (($card_type eq 'MasterCard' &&  $card_len == 16)  
		||  ($card_type eq 'Visa' && ($card_len == 13 || $card_len == 16))
		||  ($card_type eq 'American Express'   &&  ($card_len == 15))
		||  ($card_type eq 'Diners' && ($card_len == 14))
		||  ($card_type eq 'JCB' && ($card_len == 15 || $card_len == 16 ))
		)
	{return 0;}
	$prefix_type{'51'} = 'MasterCard'; $prefix_type{'52'} 	= 'MasterCard'; $prefix_type{'53'} 	= 'MasterCard';
	$prefix_type{'54'} = 'MasterCard'; $prefix_type{'55'}	= 'MasterCard'; $prefix_type{'4'} 	= 'Visa';
	$prefix_type{'34'} = 'American Express';  $prefix_type{'37'} = 'American Express';
	$prefix_type{'30'} = 'Diners';	$prefix_type{'36'} = 'Diners'; $prefix_type{'38'} = 'Diners';
	$prefix_type{'3'} =  'JCB';	$prefix_type{'2131'} =  'JCB';	$prefix_type{'1800'} =  'JCB';

	if 	($card_type eq 'MasterCard'){$card_prefix = substr($card_num, 0, 2);}      
	elsif($card_type eq 'Visa'){$card_prefix = substr($card_num, 0, 1);}
	elsif($card_type eq 'American Express') {$card_prefix = substr($card_num, 0, 2);}            	
	elsif($card_type eq 'Diners') {$card_prefix = substr($card_num, 0, 2);}
    elsif($card_type eq 'JCB')  {
		$card_prefix = substr($card_num, 0,1); ## Prefix only one digit
		if ( $prefix_type{$card_prefix} eq $card_type) {goto ok;} 
		$card_prefix = substr($card_num, 0,4);
	}
	if ($prefix_type{$card_prefix} ne $card_type) { return 0; }
ok:

# Now do a LUHN MOD 10 check digit check on the card number.
	$weight = 2;$sum = 0;
	for ($i = $card_len - 2; $i >= 0; $i--) 
	{	$curr_digit = substr($card_num, $i, 1);  
		$product = $weight * $curr_digit; $ones= chop($product);$sum += $ones + $product;			
		$weight = $weight % 2 + 1;}   ## 2->1,  1->2 }
	if (substr($card_num, $card_len - 1, 1) == (10 - ($sum % 10)) % 10) {return 1;}
	return 0;
}


# text,width
sub createcolumns {
	my @collines;
	@words = split(/ /,$_[0]);
	my $fl = ""; ## formated line
	my $l = 0;
	foreach $w (@words) {
		$l = $l  + length($w) + 1;
		if ($l > ($_[1] + 1)) {
			push (@collines,$fl);
			$fl=""; $l = length($w) + 1;
		}
		$fl.= "$w ";
	}
	$fl =~ s/ $//; ## letztes blank raus
	push (@collines,$fl); return @collines;
}


# Text,Feldbreite, Vorkommastellen (max. 5)
sub numbercolumns {
	my @nclines;
	my ($s,$w,$nw);
	## zusätzliche Länge
	my $fs = ($_[1] - 12). "s"; ## formatstring
#    plog "$_[0]\n";
	my @rw = split(/ /,$_[0]);
	my @words;
    foreach $w (@rw) { if ($w =~/[\w\$€,\.\d]/) {push(@words,$w);}}
    foreach $w (@words) {
#		  plog "$fs nc:$w\n";
		  $_= $w;
		  if (/[,\.\d]{3}/) { ## ist es eine Kommazahl
			  $s .= sprintf("%8s",$w);
	      } else { if (($nw%2)==0) {
						$s .= sprintf("%-4s%" . $fs,$w,""); ## Waehrung zuerst
					} else {
						$s .= sprintf("%4s%" . $fs,$w,""); ## Waehrung hinter Zahl
					}
		  } ++$nw; if  (($nw%2)==0) { push (@nclines,$s); $s ="";} 
    } 
	## "%4s" nur mit 12 als max
	if  ($nw==1) {$s2 = sprintf("%4s","") . $s; push (@nclines,$s2)}; ## nur ein wort
	return @nclines;
}



###############################################################################
# Split Post Data
# name=value
# name_required=errortext
#
sub split_post_data {
	my $i;
	my $k;
	# split the name value pairs on '&'
#	plog "split_post: $input\n";
	my @pairs =  split( /&/, $input);
	#determine the variables and their values
	foreach $pair (@pairs) {
		($name, $value) = split(/=/, $pair,2);
		$RAWF{$name} = $value;
	    $value =~ tr/+/ /; ## '+' nach ' ' 
		$_ = $name;      ##save description of required values
	    if (/_required/i) {
	       push(@required,$name);
        } else {
		   $name  = &retrans($name);    ## wg.:für Listen
		   $name  =~tr/\"\'´`\(\)}{//d; ## make secure
		   $value = &retrans($value);   ## nach ANSI für Mailausgabe
		   $value =~tr/,/ /;           ## ',' nach ' ',wg. logfile 
		   $value =~tr/\"/\'/;         ## '"' nach ' '',wg. logfile 
		   $value =~tr/\"\'´`\(\)}{//d; ## make secure
		   push(@required,"-");
		}
#		plog "FORM: $name -- $value\n";
		$FORM{$name} = $value;
    }
	# check if all required values are present
	foreach $i (@required) {
		$k = $i; 
		$k =~s/_required//;
		if ($k ne "-") {
			if ($FORM{$k} eq "") {
				push(@err_message,&trans($FORM{$i}));
			}
		}
	}
}


# http urlencoded -> html
sub trans {
  local($x) = $_[0]; local($out,$i,$l);
  $x=~s/%0D%0A/<BR>/g;
  $x=~s/%22/&quot;/g;	## HTTP Source
  $x=~s/%26/&amp;/g;	## HTTP Source
  $x=~s/%3C/&lt;/g;     ## HTTP Source
  $x=~s/%3E/&gt;/g;     ## HTTP Source
  $x =~ s/%([a-fA-F0-9][a-fA-F0-9])/pack("C",hex($1))/eg;
  $l = length($x);
  for ($i=0;$i<=$l;++$i) {
    $c =substr($x,$i,1);
	if (ord($c) >= 128) { $out=$out . "&#".ord($c).";"; } else { $out = $out . $c;}}
  return $out;
}

# ansi -> html für Suchen
sub trans2 {
	my $x = $_[0];
	$x=~s/ü/&_252;/g; $x=~s/Ü/&_220;/g;	$x=~s/ä/&_228;/g; $x=~s/Ä/&_196;/g;
	$x=~s/ö/&_246;/g; $x=~s/Ö/&_214;/g;	$x=~s/ß/&_223;/g;	return $x;
}

# ansi -> html für Kundenlogin und HTML-Mails
sub trans3 {
	my $x = $_[0];
	$x=~s/\n/<br>/g; 
	$x=~s/ü/&#252;/g; $x=~s/Ü/&#220;/g;	$x=~s/ä/&#228;/g; $x=~s/Ä/&#196;/g;
	$x=~s/ö/&#246;/g; $x=~s/Ö/&#214;/g;	$x=~s/ß/&#223;/g;	return $x;
}


# html/http -> ansi mit BR
sub retrans { $_[0] =~s/<BR>/\n/g; return &rtb($_[0]);}

# html/http -> BR als Leerzeichen
sub rtbbr {	$_[0] =~s/<BR>/ /g;  return &rtb($_[0]);}

# html/urlencode -> ansi Text
sub rtb {
	my $x = $_[0];
    $x =~ s/%([a-fA-F0-9][a-fA-F0-9])/pack("C",hex($1))/eg;
    $x =~ s/&#([0-9][0-9][0-9]);/pack("C",$1)/eg;  ## z.B. &#228; -> ä
	$x=~s/&uuml;/ü/g;$x=~s/&Uuml;/Ü/g;$x=~s/&auml;/ä/g;
	$x=~s/&Auml;/Ä/g;$x=~s/&ouml;/ö/g;$x=~s/&Ouml;/Ö/g;
	$x=~s/&szlig;/ß/g;
	$x=~s/&nbsp;/ /g;
	$x =~ s/<[^>]*>//g; ##HTML entf.
	return $x;
}

#ansi -> urlencoded
sub urlcode {
	my $x = $_[0];
	$x = rtb($x);
	$x=~s/\+/sprintf("%%%x",ord('+'))/eg;
	$x=~s/ /+/g;
	my $out ="";
	$l = length($x);
	my $i = 0;
	for ($i=0;$i<=$l;++$i) {
		$c =substr($x,$i,1);
		if (ord($c) >= 128) { $out=$out . sprintf("%%%x",ord($c)); } else { $out = $out . $c;}
	}
	return $out;
}


###############################################################################
# Ende einer Messageseite mit BACK-Button
#
sub tail {
	print "<P><FORM><INPUT TYPE=\"button\" VALUE=\"". $RES{"$lng-TEXT040"} . "\" onClick=\"history.back()\">";
	print "</FORM></P>\n<HR>$logotxt</BODY></HTML>";
}

###############################################################################
# Ende einer Messageseite mit CLOSE-Button
#
sub tailx {
	print "<P><CENTER><FORM><INPUT TYPE=\"button\" VALUE=\"" . $RES{"$lng-TEXT041"}. "\" onClick=\"self.close()\">";
	print "</FORM></CENTER></P><HR>$logotxt\n</BODY></HTML>";
}

#################################################################################
# Write message 
# Identifier __text__
sub message {
#	plog "message: $_[0] $_[1] $_[2] $_[3]\n"; 
	my $text    = $_[0];     # Ersetzungstext für Message
	my $title	= $_[1];     # Titel
	my $templ   = $_[2];     # Template benutzen falls vorhanden
	my $close   = $_[3];     # mit close button == 1 (sonst abbrechen)
	$text  =~ s/[\x0-\x1f]//g; ## CR,LF TBAS entfernen 
	plog "M,$text\n";     # Logfile Analyse
	if (length($templ)) {
		pheader();
		local @lines;
		read_templ($catalog_home .  "/"  . $templ,100);
		foreach $ln (@lines) {
			$_ = $ln;
	  	    if (/<HEAD>/i) { $_ = wkheader($_, $catalog_home .  "/"  . $templ);}
			if (/__text__/) {$_ =~ s/__text__/$text/; }
			if (/__titel__/) {$_ =~ s/__titel__/$title/; }
			my $x;
			if ($close) { $x = "self.close()"; } else 
			{ $x = "history.back()"; }
			if (/__back__/) {$_ =~ s/__back__/$x/;}
			domacro(0,-1);
		    $_ = standardids($_);
			print $_;
		}
		if ($close!=1) {exit(0);}
	} else {
		&head($title,1);
		print "<H4>$text</H4>";
		if ($close==1) {tailx();} else {tail();exit(0);}
	}
}

#################################################################################
# Write Header
# 
sub head {
	my $title = $_[0];
	pheader($_[1]);
	print "<HTML> \n <HEAD> \n <TITLE> $title </TITLE> \n </HEAD>\n"; 
	print "<BODY TEXT=\"#000080\" BGCOLOR=\"#FFFFEB\" VLINK=\"#800080\" ALINK=\"#0000FF\">\n";
}


###############################################################################
# Write System Error
#
sub ack_sys_err {
	$text= $_[0];
	&head("System Error",1);
	print "<H2>This Error has occured: <BR>$text <BR><BR></H2>";
	&tail(); exit(1);
}

###############################################################################
# no_products
# Kein Artikel im Warenkorb
sub no_products {
    message($RES{"$lng-TEXT031"},$RES{"$lng-TEXT032"},$pimage[$PGIDS_PAGEINDEX{8}],1);
}

###############################################################################
# no_zahlart
# Keine Zahlungsart ausgewählt
sub no_zahlart {
    message($RES{"$lng-TEXT033"},$RES{"$lng-TEXT034"},$pimage[$PGIDS_PAGEINDEX{8}],1);
}

#####################################################################################
# sendet mail
# to    Empfänger
# reply 
# text 	Text
sub mailto {
   my($to)    = $_[0];
   my($reply) = $_[1]; 
   my($text)  = $_[2];
   my($subj)  = $_[3];
   my($rpath) = $_[4];

   $subj = standardids($subj); ## Standardidentifier ersetzen

   plog "D, $mailprog, $to, $reply, $subj\n";

   if ($to ne '') {
	   if ($liveview) { ## nur logfile anlegen
  	       open (MAIL, ">maillog-$to.txt");
		   print MAIL "To: $to\n";
		   print MAIL "From: $reply\n";
		   print MAIL "Return-path: $rpath\n"; 
		   print MAIL "Reply-to: $reply\n";
		   print MAIL "Subject: $subj\n";
		   print MAIL "$text\n";
	   }
 	   elsif ($mailprog =~/socket,/i) {
			@INC=@main::INC;
	 		require IO::Socket;
			my @list = split(/,/,$mailprog);
			my $SMTPserver = $list[1];
			my $Port= $list[2] ? $list[2] : "25";
			if ($pipe = IO::Socket::INET->new( Proto => "tcp", PeerAddr => $SMTPserver, PeerPort => $Port) ) {
				$pipe->autoflush(1);
			 	print $pipe "HELO localhost\n";$pipe->recv($t,500);
				print $pipe "MAIL FROM:$reply\n";$pipe->recv($t,500);
				@rec = split(/,/,$to);
				foreach $r (@rec) {
					print $pipe "RCPT TO:$to\n";$pipe->recv($t,500);
				}	
				print $pipe "DATA\n"; $pipe->recv($t,500);
				print $pipe "To: $to\n";
				print $pipe "From: $reply\n";
				print $pipe "Subject: $subj\n";
				print $pipe "$text\n";
				print $pipe ".\n";    $pipe->recv($t,500);
				print $pipe "QUIT\n"; $pipe->recv($t,500);
				close $pipe;
			}
			else {
				 print  LOG "E $mailprog sending mail to $to\n"; 
				 &ack_sys_err("124 $mailprog : can not ssend mail to $to $!\n"); 

			}
		}
	    elsif ($mailprog =~/wsendmail.exe/i) {
			$mymail=$temp_cart_dir . "/" . "$key.mail";
			open(MAIL, ">$mymail") 
			|| &ack_sys_err("121 can't create $mymail $!\n"); 
			print MAIL $text; close MAIL;
			$cmdln = "$mailprog -CGI -s\"$subj\" -f$reply $to $mymail";
	   	    if (!open (MAIL, "|$cmdln")) { 
			   print  LOG "E $cmdln\n"; 
			   &ack_sys_err("124 $cmdln : can not wsend mail $!\n"); 
		    }
       } else {
	   	   if (!open (MAIL, "|$mailprog -t -f $rpath")) { 
			 print  LOG "E $mailprog sending mail to $to\n"; 
			 &ack_sys_err("124 $mailprog -t -f $rpath :can not send mail to $to $!\n"); 
		   }
		   print MAIL "To: $to\n";
		   print MAIL "From: $reply\n";
		   print MAIL "Return-path: $rpath\n"; 
		   print MAIL "Reply-to: $reply\n";
		   print MAIL "Subject: $subj\n";
		   print MAIL "$text\n";
#	print MAIL "Shop Software: IBOShop $IBOShop_version ibo\@bitwerk.net\n";
		   print MAIL "\n.\n\n";
	  }
      close (MAIL);
   }
}

##########################################
# erezugt automatische Elemente des Headers
sub wkheader {
	 my $x = $_[0];
	 my $tmplpath = $_[1];
	 
 	 # letztes Element der Pfadliste (Dateiname) entfernen
	 $tmplpath =~ /^(.*\/)/;  $tmplpath = $1; 

	 my $s;
	 ## muss direkt hinter head stehen
	 if ($x =~ /<HEAD>/i && $called_by_cgi) {
	 # bei Liveview kein Secure
		if (($secure != 1) || ($liveview)) {
			$s = "<BASE HREF=\"$script_home/$tmplpath\">\n";
			
		} else { 
			$s = "<BASE HREF=\"$sec_script_home/$tmplpath\">\n";
			$catalog_abs = $sec_catalog_abs; 
		}
		$x =~ s|<HEAD>|$s|io;
	 }
	 if ($x =~ /<\/HEAD>/i && $called_by_cgi) {
		 JSWKFunct();
	 }
	 return $x;
}

###########################################
# javascript Funktionen für Warenkorb
sub JSWKFunct {
	print "<!-- ShopPilot $IBOShop_version -->\n";
	print "<SCRIPT> \n function chgwk(xarticle,pack,min,oldvalue) { \n";
	print "var wknr;";
	my $t = qq [
		wknr = eval('document.Anz' + xarticle).elements[0].value;
	];
	print $t;
	$t = qq [
	if ((pack > 1) && (wknr%pack != 0)) {alert ('$RES{"$lng-TEXT200"}'); eval('document.Anz' + xarticle).elements[0].value = oldvalue; return false;}
	if ((min > 1) && (wknr < min) && (wknr)) {alert ('$RES{"$lng-TEXT202"}'); eval('document.Anz' + xarticle).elements[0].value = oldvalue; return false;}
	return true;
	];
	print $t;
	print "\n}\n";
	print "</SCRIPT>\n";
}

sub CheckEmail {
	if (!($_[0] =~ /([\w\-\+\.]+)@([\w\-\+\.]+)/)) {
		return 0;
	} 
	return 1;
}

#Anzeigetext, Versandk, Zahlungk
#$LZ{"0"} = ["DEUTSCHLAND",0.0,0.0];
#$LZ{"2"} = ["EU",4.2,2.2];
#$LZ{"4"} = ["SCHWEIZ",3.2,4.8];

#$PZ{"1"} = [0,2,4]; # Nachnahme
#$PZ{"2"} = [0,4]; # Kreditkarte

$LZ{1} = ["Deutschland","0-1000:500-2000:1000-2500",0];
$LZ{3} = ["Schweiz","",0];
$LZ{2} = ["EU (andere)","0-5",0];
@lzorder = (1,3,2);
$PZ{4} = [1];
$PZ{3} = [2,1,3];
$PZ{2} = [3,1,2];
$PZ{1} = [1];


return 1;
























