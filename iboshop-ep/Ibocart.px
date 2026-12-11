#! Bei diesem Programmcode ist Lesbarkeit nicht beabsichtigt. Er wird automatisch durch
#! ShopPilot erstellt und kann sich jederzeit ändern.
#! AENDERN SIE AUF KEINEN FALL ETWAS IN DIESEM PROGRAMMCODE !
# 
#! 
#! Copyright (c)  2000-2024 by IBO. All rights reserved
#! http://www.shoppilot.de  info@shoppilot.de
#! Author: Hans Ophüls, Mönchengladbach, Germany
############  Revision History ##############################################

### xcode ###############################
# daten kodieren
#
sub xcode {
	my $k =0;
	foreach $i (unpack("C*",pack("A*",$_[0]))) {
		if ($k % 4 == 0) {$y  = "!LICENSEKEY!";} 
		$i = $i ^ (0xff & $y); $i = sprintf("%02x",$i);
		push (@n,$i);$y = ($y >> 8); ++$k;}
	return join('',@n);
}


### mylogdown ##########################################################################
# download logfile
sub mylogdown {
	$year += 1900; ## Y2K
	$file = sprintf("%s/shoplog_%04d-%02d-%02d-%02d-%02d-%02d.txt", $temp_cart_dir, $year, $mon, $mday, $hour, $min, $sec);
	if ($rawkey == int("!LICENSEKEY2!")) {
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

sub setStatuswk {
	%ccount=();
	%sspcount = ();	
	++$i_itemcnt;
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
	my $xmlbuffer  = $_[4]; ##Flag zeigt XML Buffer an
	my $embed	   = $_[5];
	my $plaintext  = $_[6]; ## Textmail
	my $nobestellhinw = $_[7]; # Für Neuaufruf des Bestellformular mit Fehlermeldung

	my $is_orderform = 0; ## Kennzeichen für Bestellformular
		
#	print LOG "D, myshowcart 0:$_[0],1:$_[1],2:$_[2],3:$_[3],4:$_[4],5:$_[5],6:$_[6],7:$_[7]\n";

	my $ismail = ! ((!length($buffername)) || ($embed));
	my $display_cart = 0;
	if (!$ismail) { ## nur für HTML-Seite 
## nicht für HTML-Mail oder xml, da die Daten schon in order gelesen werden
		get_cart(); ## setzt $prodlist_sql
		readCatalog("",$prodlist_sql,2);
#		buildProduktArray();
		if ($file == 6) {
			$display_cart = 1;
			$file = "$catalog_home/$template[$PGIDS_PAGEINDEX{6}]";
		} elsif ($file == 60) {
			$display_cart = 1;
			$file = "$catalog_home/$pimage[$PGIDS_PAGEINDEX{6}]";
		}
	}

	#plog "D,$key,$catalog_home,$file,$gzahlungsart_selected ,$gzone_selected ,$zahlungstemplates[0] \n";
    
	my $cont = "weiter";
	# ist es das Bestellformular ?
	if ($file eq "")  { ## ja
		$is_orderform = 1;
		# Überprüfung ob Lieferzone bei vorhandenen Lieferzonen ausgewählt ist
		if ( ($#lzorder >= 0) && (defined($PZ{$zahlungssystemid[0]})) )
		{ ##nur wenn erstes Zahlungssystem des Händlers eine LZ hat.    
			my $found = 0;
			foreach my $k (keys(%LZ)){
				if ($k eq $gzone_selected) {
				   $found =1; last;
				} 
			}
			if (!$found) {
				no_zahlart();return; ## keine Lieferzone angegeben
			}
		}	
		
		## Vorlage für Zahlungsart bestimmen
		if ($#zahlungstemplates > 1) { ## 0 für leere Zahlungsart
			if (($gzahlungsart_selected != $unknown) && $gzahlungsart_selected) {
				$file = $catalog_home .  "/" . $zahlungstemplates[$gzahlungsart_index];
			} else {no_zahlart();return;} ## keine Zahlungsart angegeben
		}
		#   Bestellhinweise vorhanden ?
		if ((defined($PGIDS_PAGEINDEX{'4'})) && ($prod ne $cont) && !$nobestellhinw) {
			$file = $catalog_home .  "/" . $template[$PGIDS_PAGEINDEX{'4'}];
			$args[0] = "showidfrpre";  ## für Logfile
		} else {
			# gibt es mehrere Zahlungsart Templates ?
			if ($#zahlungstemplates <= 1) { ## nur eine Zahlungsart
				cart_zahl(1); ##default Zahlungsart festhalten
				$file = $catalog_home .  "/" . $zahlungstemplates[1]
			}
			$args[0] = "showidfr";  ## für Logfile
		}
	}
	if (!length($buffername)) { ## nicht für mail und embedded
		pheader($output_exp);
	}

#    plog "D--myshowcart-----  $file $#product_id \n";

    if (defined &Callback::override_template) {
        my $newfilename = &Callback::override_template($file);
        if ($newfilename) {
            $file = $newfilename;
        }
    }

	local @lines;
	# einmal stdcart.ipl lesen und ausführen.
	read_templ($file,$#product_id,"stdcart.ipl", 1); #1=iscarttempl-Flag
	
	calculateInvoice();
	
	## Global wg. domacro
	%ccount = ();
	%sspcount = ();	
	$i_itemcnt = 0; 

#--------------------------------------------------------------

	my $sum=0; my $count=0;
	my %icount = ();

	foreach $i (@extitemname) {
		$icount{$i} = 0;
	}
	foreach $i (@extitemexname) { ##subkatalog
		$icount{$i} = 0;
	}
	foreach $i (@extorderposname) { ## Positionen
		$icount{$i} = 0;
	}

	foreach $ln (@lines) {
		$_ = $ln;
  	    if (/HEAD>/i) { $_ = wkheader($_, $file) if (!length($buffername));}
	    if (defined &ShopControl::printateob) {
	  	   if (/\/body>/io) {$_ = shop_control($_) if (!length($buffername));}
 	    }
  	    
		if (/__/) {

#Ausführung von Makros an den Anfang, damit Identifier verwendet werden können
#			plog "++++	$i_itemcnt $_\n";		
			domacro($i_itemcnt,$#product_cnt,'','',2); 
      		## muss auch vor standardids stehen
		    if (/__$ph_wkprodsum\__/o) {$sum = &fpf($zwischensumme);$_ =~ s/__$ph_wkprodsum\__/$sum/;}

			$_ = &standardids($_,1,$ismail,$is_orderform); ## Kennzeich WK für ph_back, es ist mail
 			
			# bei mail kommen alle Werte aus dem Formular

			if (!$ismail) { ## für HTML-Seite / nicht für HTML-Mail

				if (/$ph_order2/o) { # Bestellformular aus Bestellhinweis aufrufen, $prod = $cont
	 				if (!$secure) {
						$_ =~ s|(http://)?$ph_order2|$script_home/!IBOSHOP!?showidfr$CLD$key$CLD$cont|o;
					} else {
						$_ =~ s|(http://)?$ph_order2|$sec_script_home/!IBOSHOP!?sshowidfr$CLD$key$CLD$cont|o;
					}
				}
				if (/$ph_sorder2/o) { # Secure Bestellformular aus Warenkorb aufrufen
					$_ =~ s|(http://)?$ph_sorder2|$sec_script_home/!IBOSHOP!?sshowidfr$CLD$key|o;
				}
			}
			if (/$ph_id/o) {
				if ($ccount{$ph_id}) {setStatuswk();} ++$ccount{$ph_id};
				if ($i_itemcnt <= $#product_cnt) {
					$_ =~ s/$ph_id/$product_id[$i_itemcnt]$czusatz1id[$i_itemcnt]$czusatz2id[$i_itemcnt]/;
				} else { $_ =~ s/$ph_id//;}
			}

			if (/$ph_id2/) { # für xcount_chg
				if ($ccount{$ph_id2}) {setStatuswk();} ++$ccount{$ph_id2};
				if ($i_itemcnt <= $#product_cnt) {
					 $_ =~ s/$ph_id2/$raw_product_id[$i_itemcnt]/; 
				} else { $_ =~ s/$ph_id2//;}
			}
		   if (/$ph_detail2/o) {
				if ($ccount{$ph_detail2}) {setStatuswk();} ++$ccount{$ph_detail2};
				if (($i_itemcnt <= $#product_cnt) && ($ctempl[$i_itemcnt] ne '-1')) {
					my $temp_itemid = $raw_product_id[$i_itemcnt];
					if (length($chitid[$i_itemcnt])) {$temp_itemid =  $chitid[$i_itemcnt];} ## Variante
					$_ =~ s|(http://)?$ph_detail2|$script_home/!IBOSHOP!?showd$cpgid[$i_itemcnt]$CLD$key$CLD$temp_itemid|;
				} else {$_ =~ s/$ph_detail2//;}
		   }
		   if (/$ph_image/o) {
				if ($ccount{$ph_image}) {setStatuswk();} ++$ccount{$ph_image};
				if (($i_itemcnt <= $#product_cnt) && (length($cimage[$i_itemcnt]) > 3) ) {
					my $imgtxt="<img border=\"0\" width=\"60\" src=\"$catalog_abs/$cimage[$i_itemcnt]\" alt=\"$itemid\">";
					if ($ctempl[$i_itemcnt] ne '-1') {
						my $temp_itemid = $raw_product_id[$i_itemcnt];
						if (length($chitid[$i_itemcnt])) {$temp_itemid =  $chitid[$i_itemcnt];} ## Variante
						$imgtxt="<a href=\"$script_home/!IBOSHOP!?showd$cpgid[$i_itemcnt]$CLD$key$CLD$temp_itemid\" title=\"Detail\"><img border=\"0\" width=\"60\" src=\"$catalog_abs/$cimage[$i_itemcnt]\" alt=\"Detail\"></a>";
					}
					$_ =~ s/$ph_image/$imgtxt/;
				} else {$_ =~ s/$ph_image//;}
		   }
		   if (/$ph_product/o) {
				if ($ccount{$ph_product}) {setStatuswk();} ++$ccount{$ph_product};
				if ($i_itemcnt <= $#product_cnt) {
					my $prod = $cdesc[$i_itemcnt]; 
					if($xmlbuffer) {$prod =~ s/<[^>]*>//g;} ##HTML entf.
					$_ =~ s/$ph_product/$prod/;
					} else { $_ =~ s/$ph_product//;	}
		    }
		    if (/$ph_hproduct/o) {
				if ($ccount{$ph_hproduct}) {setStatuswk();} ++$ccount{$ph_hproduct};
				if ($i_itemcnt <= $#product_cnt) {
					my $prod = $chdesc[$i_itemcnt]; 
					if($xmlbuffer) {$prod =~ s/<[^>]*>//g;} ##HTML entf.
					$_ =~ s/$ph_hproduct/$prod/;
					} else { $_ =~ s/$ph_hproduct//;	}
		    }
		    
			if (/$ph_ximage/o) { # für Thumbnail
				if ($ccount{$ph_ximage}) {setStatuswk();} ++$ccount{$ph_ximage};
				if ($i_itemcnt <= $#product_cnt) {
					 $_ =~ s/$ph_ximage/$cimage[$i_itemcnt]/; 
				} else { $_ =~ s/$ph_ximage//;}
			}
		    if (/__$ph_count\__/o) {
				if ($ccount{$ph_count}) {setStatuswk();} ++$ccount{$ph_count};
				if ($i_itemcnt <= $#product_cnt) {
					$count = $count + $product_cnt[$i_itemcnt];
					  $_ =~ s/__$ph_count\__/$product_cnt[$i_itemcnt]/;
					} else {  $_ =~ s/__$ph_count\__//;	}
		    }
		    if (/$ph_count_chg/o) {
				if ($ccount{$ph_count_chg}) {setStatuswk();} ++$ccount{$ph_count_chg};
				if ($i_itemcnt <= $#product_cnt) {
					foreach $ex (@extitemname) {
						$m = "cex$ex";
						if ($ex eq "WKPACK") {$i_wk_pack = extr($$m[$i_itemcnt]);}
						if ($ex eq "WKMIN")  {$i_wk_min = extr($$m[$i_itemcnt]);}
					}
					foreach $ex (@extitemexname) { ## subkatalog Items
						$m = "cex$ex";
						if ($ex eq "WKPACK") {$i_wk_pack = extr($$m[$i_itemcnt]);}
						if ($ex eq "WKMIN")  {$i_wk_min = extr($$m[$i_itemcnt]);}
					}
					if (!$i_wk_min)  {$i_wk_min  =1;}
					if (!$i_wk_pack) {$i_wk_pack =1;}
					my $rawid=$raw_product_id[$i_itemcnt]; 
					$xarticle = $rawid; 
					$xarticle=~ s/-//g;
					$xarticle=~ s/:/_/g;
					$formtext="<form name=\"Anz$xarticle\" OnSubmit=\"return chgwk('$xarticle',$i_wk_pack,$i_wk_min,$product_cnt[$i_itemcnt])\" method=post action=\"$script_home/!IBOSHOP!?chgcart$pgid$CLD$key$CLD$rawid\" $carttarget>"
							 ."<input name=\"$rawid\" size=\"4\" maxlength=\"4\" value=\"$product_cnt[$i_itemcnt]\"$tagend>"
							 ."<input type=submit value=\"" . lang::get("TEXT022") ."\"$tagend>" 
							 ."<input type=\"hidden\" name=\"posindex\" value=\"$i_itemcnt\"$tagend></form>";
					 $count = $count + $product_cnt[$i_itemcnt];
					 $_ =~ s/$ph_count_chg/$formtext/;
				} else { $_ =~ s/$ph_count_chg//;}
		    }
		    if (/$ph_xcount_chg/) {
				if ($ccount{$ph_xcount_chg}) {setStatuswk();} ++$ccount{$ph_xcount_chg};
					if ($i_itemcnt <= $#product_cnt) {
						my $xtext="\"$script_home/!IBOSHOP!?chgcart$pgid$CLD$key$CLD$raw_product_id[$i_itemcnt]\" $carttarget";
						$_ =~ s/$ph_xcount_chg/$xtext/;
					} else { $_ =~ s/$ph_xcount_chg//;}
		    }
		    if (/$ph_wkposloesch/) {
				if ($ccount{$ph_wkposloesch}) {setStatuswk();} ++$ccount{$ph_wkposloesch};
				if ($i_itemcnt <= $#product_cnt) {
					$_ =~ s|$ph_wkposloesch|&lang::systemtext("!LDELART!")|e;
				} else {
					$_ =~ s/$ph_wkposloesch//;
				}
		    }
		    if (/__$ph_ustsatz\__/o) { ## Steuersatz pro Produkt
				if ($ccount{$ph_ustsatz}) {setStatuswk();} ++$ccount{$ph_ustsatz};
				if ($i_itemcnt <= $#product_cnt) {
				  my $ust = sprintf("%.1f%%",$custsatz[$i_itemcnt]);
				  $ust =~ s/\./$DLIM/; ## Punkt ersetzen
				  $_ =~ s/__$ph_ustsatz\__/$ust/;
				  ++$uc;
				} else { $_ =~ s/__$ph_ustsatz\__//;}
		    }
		    if (/__$ph_price\__/o) {
				if ($ccount{$ph_price}) {setStatuswk();} ++$ccount{$ph_price};
				if ($i_itemcnt <= $#product_cnt) {
					 my $price = $cprice[$i_itemcnt];
					 if(!$xmlbuffer) {$price = &fp($price);}
					 else { $price =~s/,/\./; $price = sprintf("%.2f",$price);}
					 $_ =~ s/__$ph_price\__/$price/;
				} else { $_ =~ s/__$ph_price\__//;}
		    }
		    if (/$ph_netto/o) {
				if ($ccount{$ph_netto}) {setStatuswk();} ++$ccount{$ph_netto};
				if ($i_itemcnt <= $#product_cnt) {
					 my $price = &fpf(ptonum($cprice[$i_itemcnt])/(1+$custsatz[$i_itemcnt]/100));
					 $_ =~ s/$ph_netto/$price/;
				} else { $_ =~ s/$ph_netto//;}
		    }
		    if (/$ph_singlesum/o) {	  
				if ($ccount{$ph_singlesum}) {setStatuswk();} ++$ccount{$ph_singlesum};
				if ($i_itemcnt <= $#product_cnt) {
					  my $price = ($compute_price[$i_itemcnt]*$product_cnt[$i_itemcnt]);
 					  if(!$xmlbuffer) {$price = &fp($price);}
					  else {$price = sprintf("%.2f",$price);}
					  $_ =~ s/$ph_singlesum/$price/;
				} else { $_ =~ s/$ph_singlesum//; }
		    }

			if (/$ph_zusatz/o) {
				if ($ccount{$ph_zusatz}) {setStatuswk();} ++$ccount{$ph_zusatz};
				if ($i_itemcnt <= $#product_cnt) {
						$_ =~ s/$ph_zusatz/$czusatztext[$i_itemcnt]/;
				} else {$_ =~ s/$ph_zusatz//;}
			}
			if (/$ph_kdbestnr/o) {
				if ($ccount{$ph_kdbestnr}) {setStatuswk();} ++$ccount{$ph_kdbestnr};
				if ($i_itemcnt <= $#product_cnt) {
						$_ =~ s/$ph_kdbestnr/$ckdbestnr[$i_itemcnt]/;
				} else {$_ =~ s/$ph_kdbestnr//;}
			}
			
		   foreach my $in (@gidentname_ergaenz) {
				if (/__$in\__/) {
					if ($ccount{$in}) {setStatuswk();} ++$ccount{$in};
					if ($i_itemcnt <= $#product_cnt) {
						my $kn = "c$in";
						$_ =~ s/__$in\__/$$kn[$i_itemcnt]/;
					} else {$_ =~ s/__$in\__//;}
				}
			}
		   if (!($product_id[$i_itemcnt] =~ /^$KZGS/)) { ## Nicht für Gutscheine
				foreach my $in (@gidentname_stafm) {
						if (/__$in\__/) {
							if ($ccount{$in}) {setStatuswk();} ++$ccount{$in};
							my $kn = "c$in";
							if (($i_itemcnt <= $#product_cnt) && extr($$kn[$i_itemcnt]) ) {
								$_ =~ s/__$in\__/$$kn[$i_itemcnt]/;
							} else {$_ =~ s/__$in\__//;}
						}
				}
				my $n = 0;
				foreach my $in (@gidentname_stafp) {
						my $inm = "c$gidentname_stafm[$n]";
						if (/__$in\__/) {
							if ($ccount{$in}) {setStatuswk();} ++$ccount{$in};
								if (($i_itemcnt <= $#product_cnt) && extr($$inm[$i_itemcnt]) ) {
									my $kn = "c$in"; 
                                    my $v;
                                    if (length('!STAFFPROZENT1!')) {
                                        $v = $$kn[$i_itemcnt] . ' %';
                                    } else {
                                        $v = &fp($$kn[$i_itemcnt]);
                                    }
									$_ =~ s/__$in\__/$v/;
								} else {$_ =~ s/__$in\__//;}
						}
						++$n;
				}
			} else {
				$_ =~ s/__staf\w\d__//g; # für Gutscheine entfernen
			}		

			$FORM{'XTOTALSUM'} =  $cp_sumto;
			$FORM{'XTOTSUMNET'} =  $cp_sumto - $cp_taxto;
		    if (/$ph_totalsum/o) {
				my $sum;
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
						my $x = lang::get("TEXT013") || "!USTTEXT!";
 						$_ =~ s/$ph_tax_text/$x/;
					} else {$_ =~ s/$ph_tax_text//;}
		    }




	#Umsatzsteuer  Satz 1 -3
			my @ustvalues = ($ph_tax1,$ph_tax2,$ph_tax3);
			my @ustbez    = ($ph_tax1_text,$ph_tax2_text,$ph_tax3_text);
			
			for (my $i=0; $i < 3; ++$i) {
				my $ph  = $ustvalues[$i]; 
				$FORM{"XTAX$i"} = $cp_taxtotals[$i];
				$FORM{"XTAXP$i"} = $g_val_add_tax[$i];
			    if (/$ph/) { ## Umsatzsteuer
					my $tax;
					if(!$xmlbuffer) {					
						if (($cp_taxtotals[$i] > 0.001) || ($h_ust_immer_anz > 0)) { 
							$tax = &fpf($cp_taxtotals[$i]);
							$_ =~ s/$ph/$tax/;
						} else {$_ =~ s/$ph//;}
					} else {
						$tax =sprintf("%.2f",$cp_taxtotals[$i]);
						$_ =~ s/$ph/$tax/;
					}
				}
				my $ph  = $ustbez[$i]; ## Steuersatz pro Produkt 
				if (/$ph/) { 
					my $ust = sprintf("%$w.1f%%",$g_val_add_tax[$i]);
					if(!$xmlbuffer) {					
						if (($cp_taxtotals[$i] > 0.001) || ($h_ust_immer_anz > 0)) { 
							$ust =~ s/\./$DLIM/; ## Punkt ersetzen
							$_ =~ s/$ph/$ust/;
						} else {$_ =~ s/$ph//;}
					} else {
						$_ =~ s/$ph_tax2_text/$ust/;
					}
				}
 			}
			
	#Kundenspezifischer Rabatt
			$FORM{'XMYRABATT'} = $myrabattbetrag; ## als Benutzdef. Feld für ORDERS
		    if (/__$pf_myrabbetrag\__/o) { ## einschl. Umsatzsteuer
					if (($myrabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
						$sum = &fpf($myrabattbetrag);
						$_ =~ s/__$pf_myrabbetrag\__/$sum/;
					} else {$_ =~ s/__$pf_myrabbetrag\__//;}
		    }
	#Rabatt
			$FORM{'XRABATT'} = $rabattbetrag; ## als Benutzdef. Feld für ORDERS
		    if (/$ph_rabatt/o) { ## einschl. Umsatzsteuer
					if (($rabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
						$sum = &fpf($rabattbetrag);
						$_ =~ s/$ph_rabatt/$sum/;
					} else {$_ =~ s/$ph_rabatt//;}
		    }
		    if (/$ph_rabatt_text/o) { ## Text für Rabatt
					if (($rabattbetrag < -0.001) || ($h_rabatt_immer_anz > 0)) { 
						my $val = $h_RabattText || lang::get("TEXT012");
						$_ =~ s/$ph_rabatt_text/$val/;
					} else {$_ =~ s/$ph_rabatt_text//;}
		    }
	#Mindermenge
			$FORM{'XMINDERMENGE'} = $minderbetrag; ## als Benutzdef. Feld für ORDERS
		    if (/$ph_minder/o) { ## einschl Umsatzsteuer
					if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) { 
						$sum = &fpf($minderbetrag);
						$_ =~ s/$ph_minder/$sum/;
					} else {$_ =~ s/$ph_minder//;}
		    }
		    if (/$ph_minder_text/o) { ## Text für Mindermenge
					if (($minderbetrag > 0.001) || ($h_minderk_immer_anz > 0)) {
						my $val = $h_MinderKText || lang::get("TEXT216");
						$_ =~ s/$ph_minder_text/$val/;
					} else {$_ =~ s/$ph_minder_text//;}
		    }
	#Versand
			$FORM{'XVERSAND'} = $versandbetrag; ## als Benutzdef. Feld für ORDERS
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
						my $val = $h_VersandKText || lang::get("TEXT011");
						$_ =~ s/$ph_versand_text/$val/;
					} else {$_ =~ s/$ph_versand_text//;}
		    }
			#Zahlungsart ausgeben
			$FORM{'XZAHLUNG'} = $zahlkosten;
		    if (/$ph_zahlungsart_betrag/o) { ## Zusatzkosten Zahlungsart
					if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { 
						$sum = &fpf($zahlkosten);
						$_ =~ s/$ph_zahlungsart_betrag/$sum/;
					} else {$_ =~ s/$ph_zahlungsart_betrag//;}
		    }
		    if (/$ph_zahlungsart_text/o) { ## Text für Zahlungsart
				    my $x;
					if (($zahlkosten != 0) || ($h_zahlungsk_immer_anz > 0)) { 
						if ($gzahlungsart_index > 0) {
						   $x = $zahlungstext[$gzahlungsart_index];
						}
					}
					$FORM{'XZAHLARTTEXT'} = $x;
					$_ =~ s/$ph_zahlungsart_text/$x/;
		    }
		    if (/$ph_zonen_text/o) { ## Text für Versandzone
				    my $x;
					if ($gzone_selected > 0) {
						$x = ${@LZ{$gzone_selected}}[0];
					}
					$_ =~ s/$ph_zonen_text/$x/;
		    }
	#Zonen Auswahl
			if (/$ph_zonen/o) {
#			  plog "D,++++++ $#lzorder\n";
			  if ($#lzorder > 0) {
				my %ZHASH =();
				my %dummy =();
				make_zhash(\%ZHASH,\%dummy);

				  my $t = qq {<a href="javascript:void(0);" name="anchor_zonen"></a><form name="zonen" method=post action="$script_home/!IBOSHOP!?chgzone,$key#anchor_zonen"><select name="zone" onChange='document.zonen.submit()'>};
				  if (!$my_ivalue{'ZALZLOCK'}) { ## bitte auswählen
						$t.="<option value=\"$unknown\">" . lang::get("TEXT121") . "\n";
				  }
	 			  foreach my $l (@lzorder) { # lzorder ist die Sortierreihenfolge
# 					 plog "+++++++++++ lieferzone2: $z\n";
					 if (defined($ZHASH{$l})) { # nur zonen die auch bei Zahlungssystem berücksichtigt sind
						 my $z = $ZHASH{$l};
		 			     if ((!$my_ivalue{'ZALZLOCK'}) || ($gzone_selected == $l)) { 
				 			$t .= "<option value=\"$l\"";
							if ($gzone_selected == $l) { $t .= " selected "; }
							$t .= ">$z\n";
						 }
					  }
				  }
				  $t .= qq {</select><noscript><input type=submit value="lang::get("TEXT023")"$tagend></noscript></form>};
				  $_ =~ s/$ph_zonen/$t/;
	  		  #falls nur eine oder keine Zone definiert ist
			  } else {$_ =~ s/$ph_zonen//};
			}


	#Zahlungsart Auswahl
		    if (/$ph_zahlungsart/o) {
				my $alterorder = 0;
				my $line = $_; # $_ wird verändert
				if (defined($PGIDS_PAGEINDEX{'9'})) { $alterorder = 1;}
				# alterorder sorgt dafür, dass bei Änderung in den Bestellablauf
				# zurückgesprungen wird.
			 
                my @zahlarten = zahlarten_getAvailable({ bAllowUnknown => (!$alterorder || $display_cart), bAltorder => $alterorder});
                #bei altorder "Bitte auswählen" unterdrücken
                if (scalar(@zahlarten)) {
                    my $out = qq {<a href="javascript:void(0);" name="anchor_zahlart"></a><form name="zahlungsart" method=post action="} . (($secure && $alterorder) ? $sec_script_home : $script_home) . qq{/!IBOSHOP!?chgzahl,$key#anchor_zahlart">\n};
                    if (($alterorder) && (!$display_cart)) { ## falls alternativer Bestellvorgang und nicht im Warenkorb
						$out .= qq{<input type ="hidden" name="xforwardpage" value="orderstep3"$tagend>\n};
					} 
                    $out .= qq{<select name="zahlartwert" onChange='document.zahlungsart.submit()'>\n};
                    
                    foreach my $pZahlart (@zahlarten) {
                        $out .= "<option value=\"$pZahlart->{id}\"";
                        if ($gzahlungsart_selected == $pZahlart->{id} ) { $out .= " selected "; }
                        $out .= ">$pZahlart->{label}</option>\n";
                    }
                    
                    $out .= qq {</select><noscript><input type=submit value="lang::get("TEXT023")"$tagend></noscript></form>};
                    
                    $_ = $line;
                    $_ =~ s/$ph_zahlungsart/$out/;
                } else {
                    $_ =~ s/$ph_zahlungsart/ /
                }

			}
	#Zahlungsart Auswahl
		    if (/$ph_zahlunradio/o) {
                my $alterorder = 0;
				if (defined($PGIDS_PAGEINDEX{'9'})) { $alterorder = 1; }
				# alterorder sorgt dafür, dass bei Änderung in den Bestellablauf
				# zurückgesprungen wird.

                my @zahlarten = zahlarten_getAvailable({ bAllowUnknown => 0,bAltorder => $alterorder });
                if (scalar(@zahlarten)) {
                    my $out = qq {<a href="javascript:void(0);" name="anchor_zahlartradio"></a><form name="zahlungradio" method=post action="} . ($secure ? $sec_script_home : $script_home) . qq{/!IBOSHOP!?chgzahl,$key#anchor_zahlartradio">\n};
                    if ($alterorder) { ## falls alternativer Bestellvorgang
						$out .= qq{<input type ="hidden" name="xforwardpage" value="orderstep3"$tagend>\n};
					} 
                    
                    foreach my $pZahlart (@zahlarten) {
                        my $outItem = qq {<input type="radio" name="zahlartwert" value=\"$pZahlart->{id}\" onclick='document.zahlungradio.submit()'};
                        if ($gzahlungsart_selected == $pZahlart->{id}) { $outItem .= " checked "; }
                        $outItem .= "$tagend>$pZahlart->{label}<br$tagend>\n";
                        
                        if (defined(&Callback::override_zahlartradio_item)) {
                            $outItem = &Callback::override_zahlartradio_item(
                                html => $outItem,
                                pZahlart => $pZahlart,
                                bIsChecked => ($gzahlungsart_selected == $pZahlart->{id}),
                            );
                        }
                        
                        $out .= $outItem;
                    }
                    
                    $out .= qq {<noscript><input type=submit value="lang::get("TEXT023")"$tagend></noscript></form>};
                    
                    $_ =~ s/$ph_zahlunradio/$out/;
                    
                } else {
                    $_ =~ s/$ph_zahlunradio/ /
                }
            
			}
		    if (/$ph_totalcount/o) { $_ =~ s/$ph_totalcount/$count/; }
		    if (/$ph_server/o) { # nur fuer Bestellformular
					if ($secure != 1) {$repl = "$script_home\/!IBOSHOP!?order,$key";}
					else { $repl = "$sec_script_home\/!IBOSHOP!?order,$key,$secflag";}
					$_ =~ s|(http://)?$ph_server|$repl|;
		    }
		    if (/$ph_zusatz1/o) {
				if ($ccount{$ph_zusatz1}) {setStatuswk();} ++$ccount{$ph_zusatz1};
				if (($i_itemcnt <= $#product_cnt) && (length($czusatz1[$i_itemcnt]) >= 1)){
					  $_ =~ s/$ph_zusatz1/$czusatz1[$i_itemcnt]/; } 
				else {$_ =~ s/$ph_zusatz1//;}
		    }
		    if (/$ph_zusatz2/o) {
				if ($ccount{$ph_zusatz2}) {setStatuswk();} ++$ccount{$ph_zusatz2};
				if (($i_itemcnt <= $#product_cnt) && (length($czusatz2[$i_itemcnt]) >= 1)) {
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
			foreach $i (@extorderposname) {
			   if (/__$i\__/) {
						my $n = "ccartident_$i";
#						plog "xxxxex: @extorderposname $i $$n[$icount{$i}] $_ \n";
						if ($icount{$i} <= $#product_cnt)  {
							$_ =~ s/__$i\__/$$n[$icount{$i}]/; }
						else {$_ =~ s/__$i\__//;}
						++$icount{$i};
				}
			}			

			## Aus Datenbasis, nicht aus Formular
			$_ =~ s/__$pf_Kundennr\__/$my_kundennr/o;
			$_ =~ s/__$pf_mycatalog\__/$my_subcatid/o;
			if (length($my_login)) { ## nur für angemeldete Kunden
				$_ =~ s/__$pf_user\__/$my_login/o;
				$_ =~ s/__$pf_pass\__/$my_passwd/o;
			}

			## Aus Datenbasis, nicht aus Formular
			if (!$plaintext) { # Nicht für Textmails
				$_ =~ s|__$pm_name\__|$h_name|og;
				$_ =~ s|__$pm_zusatz\__|$h_zusatz|og;
				$_ =~ s|__$pm_imp\__|$h_impressum|og;
			}
			$_ =~ s|__$pm_logo\__|$h_logo|og;
			$_ =~ s|__$pm_url\__|$h_url|og;

			my $t = sprintf("-%.2f%%",$my_rabatt);
			$_ =~ s|__$pf_myrabatt\__|$t|og;
            
            # Benutzerdef. Felder für Händler
            foreach $i (@extmerchname) {
                my $varname = "h_$i";
#	        	plog "$i $$varname\n";
        		my $v = $$varname; 
        		$_ =~ s|__$i\__|$v|g;
        	}

			if (!$ismail) { ## für HTML-Seite / nicht für HTML-Mail
# Werte kommen für Mail aus %FORM
			    if (/$ph_delwk/) {$_ =~ s|$ph_delwk|&lang::systemtext("!WKLOESCHEN!")|e;}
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
	     	$_ =~ s/__(\w|:)+__//g; ## remove unused tags
			print !IBOSTATIC_MAKE_STATIC!;
		}
	}
}

# return: Array({ id => ZAHLARTID, label => BEZEICHNUNG }, ...)
sub zahlarten_getAvailable {
    my $bAllowUnknown = $_[0]->{bAllowUnknown}; # Option --- Bitte wählen --- erlauben.
                                                # Combo: ja, Radio: nein
    my $bAltOrder = $_[0]->{bAltOrder};
    if ($my_ivalue{'ZALZLOCK'}) {
        $bAllowUnknown = 0;
    }
         
    my @out = (); ## 
    my $lastzahlindex;
    
    if ($#zahlungstext > 1) { ## 1 wg. es wird beim Einlesen ein Dummy gepusht    
	    #    plog "D,++++++ $#zahlungstext $#zonen  $#lzorder \n";

        # --- Bitte auswählen --- wird zum Schluss eingefügt, falls andere Zahlarten ausgegeben werden.

        # nur Anzeigen bei
        # - mehr als eine Zahlungsart
        # - eine Zahlungszone ist ausgewählt und es gibt mindestens eine Zone
        if (($gzone_selected >= 0) && ($#lzorder > 0) ) {
            my $found = 0;
            for (my $c = 1; $c <= $#zahlungstext; ++$c) {
                # Nicht angemeldete Kunden bekommen nur Zahlungsarten unter 1000 zu sehen
                if ( (($zahlungssystemid[$c] < 1000) || isZahlungsartEnabled($zahlungssystemid[$c])) &&
                   !isZahlungsartDisabled($zahlungssystemid[$c],$g_excludeZahlart) ) {  
#								plog "zahlungssystemid: $zahlungssystemid[$c] $#zahlungstext\n";
                    for my $x (@{$PZ{$zahlungssystemid[$c]}})  {
#									plog "D,land: $x $gzone_selected\n";
                        if ($x == $gzone_selected) {
                            if ((!$my_ivalue{'ZALZLOCK'}) || ($gzahlungsart_selected == $zahlungssystemid[$c])) { 
                                push(@out, { id => $zahlungssystemid[$c], label => $zahlungstext[$c] });
                                $found = 1;
			                    $lastzahlindex = $zahlungssystemid[$c];
                            }
                        }
                    }
                }
            }
        } elsif ($#lzorder <= 0) {	# alle Zahlungsarten darstellen			    
            for (my $c = 1; $c <= $#zahlungstext; ++$c) { ## 0 ist keine Zahlungsart ausgewählt
                # Nicht angemeldete Kunden bekommen nur Zahlungsarten unter 1000 zu sehen
                if ( (($zahlungssystemid[$c] < 1000) || isZahlungsartEnabled($zahlungssystemid[$c])) &&
                     !isZahlungsartDisabled($zahlungssystemid[$c],$g_excludeZahlart) ) {    
                    push(@out, { id => $zahlungssystemid[$c], label => $zahlungstext[$c] });
                    $lastzahlindex = $c;
               }
            }
        } else { #nicht darstellen
        }
        if (scalar(@out) == 1) { # Bitte wählen nicht darstellen
			cart_zahl($lastzahlindex); # Diese Zahlart selektieren
			return @out;
        }
        if ($bAllowUnknown && scalar(@out)) {
            unshift(@out, { id => $main::unknown, label => lang::get("TEXT121") });
        }	
    }
    if (($#zahlungstext == 1) && $bAltOrder) { ## Altorder und nur eine Zahlungsart
		## Dann doch Select mit dieser Zahlungsart ausgeben    
        push(@out, { id => $zahlungssystemid[1], label => $zahlungstext[1] });
    }
    
    return @out;
}

# mehrfache Ausführung verhindern
$is_calculated = 0;
$cp_sumto_wertgs=0; # Summe Wertgutscheine 
sub calculateInvoice {
	my $k=0; my $tax;
	my $discount =  $h_RabattSatz;

	my $cp_shippingto;
	my $relvoucherindex = -1;
	my $lbsautoflag = 0;
	my $freeshipping = 0;
    my $direktberechnung = 0;

	# nur weiter, wenn erste Ausführung
	if ($is_calculated) { return; }
	$is_calculated = 1;
	$gvoucher_min_order_value = 0;  ## Mindestbestellwert Gutschein
    $g_excludeZahlart =""; ## Auszuschliessende Zahlarten
 
	if (defined &Callback::modify_discount_rate) {
		$discount += Callback::modify_discount_rate($discount);
	}
 	$discount = 1 - $discount/100; 
	my $net = $h_ust_netto_preise; 	## Preise enthalten keine UST

	my %IDName =();
	@cdesc=();@chdesc=();@chitid=();@cpgid=();
	@cimage=();@cstafm1=();@cstafm2=();@cstafm3=();@cstafp1=();@cstafp2=();@cstafp3=();@cstafp4=();
	@cergaenz1=();@cergaenz2=();@cergaenz3=();@cergaenz4=();@czusatztext=();@ctempl=();@ckdbestnr=();

#	plog "+++++ CALCUALTE	Invoice\n";

	my $tax_nr;
	my $cp_tax;
	@cp_taxtotals=();
	
	# für Staffelpreisberechnung bei Produktkombi über Varianten
	my %KOMBICNT =();
	foreach $itid (@product_id) {
		my $artikel=$PIDS_SUBITEM{$itid}; ## ist es eine Variante
		if (length($artikel)) {
			$KOMBICNT{$artikel} += 	$product_cnt[$k];
		} 		
		++$k;
	}
	$k = 0;
	foreach $itid (@product_id) {

	   my $artikel=$PIDS_SUBITEM{$itid}; ## ist es eine Variante
	   if (length($artikel) == 0) {
		   push(@chdesc,""); ## keine Variante
		   $artikel = $itid;
	   } else { 
		   push(@chdesc,$PIDS_DESC{$artikel});
	   }
	   push(@chitid,$artikel); ## Artikelnummer des Haupartikels, sonst leer
	   push(@cpgid,$PIDS_PGID{$artikel});
	   push(@ctempl,$PIDS_TEMPL{$artikel});
	   push(@cimage,$PIDS_IIMAGE{$artikel});
	   push(@cdesc,$PIDS_DESC{$itid});
	   push(@cstafm1,$PIDS_STAFM1{$artikel});
	   push(@cstafm2,$PIDS_STAFM2{$artikel});
	   push(@cstafm3,$PIDS_STAFM3{$artikel});
	   push(@cstafm4,$PIDS_STAFM4{$artikel});
	   push(@cstafp1,$PIDS_STAFP1{$artikel});
	   push(@cstafp2,$PIDS_STAFP2{$artikel});
	   push(@cstafp3,$PIDS_STAFP3{$artikel});
	   push(@cstafp4,$PIDS_STAFP4{$artikel});
	   push(@cergaenz1,$PIDS_ERGAENZ1{$artikel});
	   push(@cergaenz2,$PIDS_ERGAENZ2{$artikel});
	   push(@cergaenz3,$PIDS_ERGAENZ3{$artikel});
	   push(@cergaenz4,$PIDS_ERGAENZ4{$artikel});
	   push(@czusatztext,$PIDS_ZUSATZTEXT{$artikel}); ## Zusatztext für Mail
	   push(@ckdbestnr,$PIDS_KDBESTNR{$artikel}); ## Kundenbestellnr

 	   foreach $i (@extitemname) {
			my $n = "cex$i";
			my $m = "PIDE_$i";
			if ($i eq "LBSAUTO") {$lbsautoflag = 1;}
## Falls benutzzerdef. Feld für Variante Leer Wert von Hauptartikel
		    push(@$n,$$m{$itid} || $$m{$artikel});
			$IDName{$i} = 1;
#			plog "$i $n $m $itid exitem $$m{$itid} $$m{$artikel}\n";
	   }
 	   foreach $i (@extitemexname) {
		   my $n = "cex$i";
 		   my $m = "PIDE_$i";
		   if ($i eq "LBSAUTO") {$lbsautoflag = 1;}
		   if (!$IDName{$i}) { # damit auch der Wert "0" gepusht werden kann
			  if(length($$m{$itid})) {
				push(@$n,$$m{$itid});
			  } else {  
				push(@$n," ");
			  }
		   }
#		   plog "$i $n $m $itid exitemex $$m{$itid} \n";
	   }
	   if (length($cart_custp[$k])) { ## custom price
			push(@cprice,$cart_custp[$k]);
	   } elsif ($itid =~ /^$KZGS/) { ## Gutschein
			if ($gvoucher_min_order_value < $PIDS_STAFP1{$artikel}) {
				$gvoucher_min_order_value = $PIDS_STAFP1{$artikel};
			}
			if ($PIDS_STAFM1{$artikel} == 1) { ## prozent
				$relvoucherindex =$k; ## später berechnen 
				push(@cprice,"");
			} else {
				$cp_sumto_wertgs += $PIDS_PRICE{$itid};
				push(@cprice,$PIDS_PRICE{$itid});
			}
	   } else { ## Standardpreisberechnung
			# bei Varianten ist $KOMBICNT == $product_cnt
			# bzw die Summe aller Varianten des gl. Hauptartikels
			# bei Hauptartikeln ist $KOMBICNT nicht definiert
			my $pcnt;
			if (!STAFFVARCOLA!) {
			   $pcnt = $KOMBICNT{$artikel} || $product_cnt[$k];
			} else { $pcnt = $product_cnt[$k]; }
			
			my $stafid = $artikel;
			if ($itid ne $artikel) { ## Variante
				if  ($PIDS_STAFM1{$itid} > 0) { ## Staffelpreise für Varianten
					$stafid = $itid;		
				}
			}
			
			
# Zuordnung der Stafelpreise modifizieren 			
		    if (defined &Callback::modify_price_quantity_scale) {
				($PIDS_PRICE{$itid},$PIDS_STAFM1{$stafid},$PIDS_STAFM2{$stafid},
				$PIDS_STAFM3{$stafid},$PIDS_STAFM4{$stafid},
				$PIDS_STAFP1{$stafid},$PIDS_STAFP2{$stafid},
				$PIDS_STAFP3{$stafid},$PIDS_STAFP4{$stafid}) = 
				Callback::modify_price_quantity_scale($PIDS_PRICE{$itid},$PIDS_STAFM1{$stafid},$PIDS_STAFM2{$stafid},
												  $PIDS_STAFM3{$stafid},$PIDS_STAFM4{$stafid},
												  $PIDS_STAFP1{$stafid},$PIDS_STAFP2{$stafid},
												  $PIDS_STAFP3{$stafid},$PIDS_STAFP4{$stafid},$itid);
		    }	
# Ermittelung des Staffelpreises
			if  (($pcnt >= extr($PIDS_STAFM4{$stafid})) && (extr($PIDS_STAFM4{$stafid}) > 0)) {
				push(@cprice,!STAFFPROZENT1!$PIDS_STAFP4{$stafid}!STAFFPROZENT2!);
			} else {
				if  (($pcnt >= extr($PIDS_STAFM3{$stafid})) && (extr($PIDS_STAFM3{$stafid}) > 0)) {
				push(@cprice,!STAFFPROZENT1!$PIDS_STAFP3{$stafid}!STAFFPROZENT2!);
				} else {
					if  (($pcnt >= extr($PIDS_STAFM2{$stafid})) && (extr($PIDS_STAFM2{$stafid}) > 0)) {
							push(@cprice,!STAFFPROZENT1!$PIDS_STAFP2{$stafid}!STAFFPROZENT2!);
					} else {
						if  (($pcnt >= extr($PIDS_STAFM1{$stafid})) && (extr($PIDS_STAFM1{$stafid}) > 0)) {
								push(@cprice,!STAFFPROZENT1!$PIDS_STAFP1{$stafid}!STAFFPROZENT2!);
						} else { 
							push(@cprice,$PIDS_PRICE{$itid});
						}
					}
				}
			}

	   }	
#	   plog "XXXXXXY $itid $artikel $PIDS_ZUSATZTEXT{$artikel}\n";

	   if ($PIDS_USTSATZ{$artikel} == 1) {$tax = $g_val_add_tax[1]; $tax_nr = 1;}
	   elsif ($PIDS_USTSATZ{$artikel} == 2) {$tax = $g_val_add_tax[2]; $tax_nr = 2;}
	   else {$tax = $g_val_add_tax[0]; $tax_nr = 0;}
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

#	   plog "price  ($itid): $_\n";

	   $_ =~s/,/\./;             ## Komma durch Punkt ersetzen;
	   if ($_ =~ s/([+-]?\d+\.?\d*)/$1/) {## Text entfernen
		   $_ = $1;
	   } else { $_ = '0'; } ## Leerstring oder keine Zahl
	   
	   if ($lbsautoflag && length($PIDE_LBSAUTO{$itid}) && (int($PIDE_LBSAUTO{$itid}) <= 0)) { $_ = '0';} ## kein Lagerbestand
	   
	   if (defined &Callback::modify_int_price) {
	      $_ = Callback::modify_int_price($k,$#product_cnt);
	   }	
	   push(@compute_price,$_);
#	   plog "compute_price  ($itid): $_\n";

	   $cp_sumto += $_ * $product_cnt[$k];
	   $cp_sumto_discount += $_ * $product_cnt[$k];
	   if ($cexNODISCOUNT[$k] > 0) { ## kein Rabatt für diesen Artikel 
		   $cp_sumto_discount -= $_ * $product_cnt[$k];
	   }
	   
#	   plog "cp_sumto ($itid): $cp_sumto\n";

	   # Mwst-Betrag
	   if ($net > 0) {$cp_tax = ($tax/100) * $_ * $product_cnt[$k];}
	   else {$cp_tax = (1 - 100/($tax + 100)) * $_ * $product_cnt[$k];}

	   $cp_taxtotals[$tax_nr] += $cp_tax;
	   $cp_taxto += $cp_tax;

	   # Versandkosten je Artikel im benutzerdefinierten Feld XSHIPPING 
	   if ($cexXSHIPPING[$k] =~ /(\d+)D$/) {
			 $direktberechnung = 1;
			 $versandbetrag += versandtabelle($1) * $product_cnt[$k];  
#			plog "DDDDDDDD $cexXSHIPPING[$k] $versandbetrag\n";
	   } else { # Versandkostenfrei in bestimmten Zonen
			if ($cexXSHIPPING[$k] =~ /(-?\d+)F$/) {
				$freeshipping = 1;
				$cexXSHIPPING[$k] = $1;
			}	
			$cp_shippingto +=  $cexXSHIPPING[$k] * $product_cnt[$k]; 
#			plog "++++++++ $cexXSHIPPING[$k] $cp_shippingto\n";
	   }

	   # auszuschließende Zahlungsarten
	   if (length($cexXZAHLARTEX[$k])) {
	     my @ex = split(',',$cexXZAHLARTEX[$k]);	
   	     my @inex = split(',',$g_excludeZahlart);
		 foreach my $e (@ex) {
			my $found = 0;			
		    foreach my $ie (@inex) {
				if ($ie == $e) {
				  $found = 1;
				  last;
				}
			}
			if (!$found) { ## nicht gefunden anhängen
				push(@inex,$e);
			}
		 }	
   	     $g_excludeZahlart = join(",",@inex);
	   } 


	   push(@cp_sum,$_ * $product_cnt[$k]);
	   ++$k;
	}
# Prozentualer Gutschein
	if ($relvoucherindex >= 0) {
#		plog "Summe: $cp_sumto Summe GS: $cp_sumto_wertgs\n";
		my $prozent = $PIDS_PRICE{$product_id[$relvoucherindex]};
		my $gswert = ($cp_sumto_discount - $cp_sumto_wertgs) * $prozent/100; # prozent von nur rabattierbare Artikel
		$cp_sumto += $gswert;
		$cprice[$relvoucherindex] = $gswert;
		$compute_price[$relvoucherindex] = $gswert;
		my $tax = $custsatz[$relvoucherindex];
	    # Mwst-Betrag
	    if ($net > 0) {$cp_tax = ($tax/100) * $gswert;}
	    else {$cp_tax = (1 - 100/($tax + 100)) * $gswert;}
		$cp_taxtotals[$tax_nr] += $cp_tax;
		$cp_taxto += $cp_tax;
	}    
	
	$rabattbetrag = 0.0;
	$zwischensumme= $cp_sumto;
	$g_wkprodsum = $zwischensumme;
#	plog "+++++ test defined invoice_addpos\n";

	if (defined &Callback::invoice_addpos) {
#		plog "+++++ is defined invoice_addpos\n";
        my $taxold = $cp_taxto;
		&Callback::invoice_addpos("main::cp_sumto","main::cp_sumto_netto","main::cp_taxto",$g_val_add_tax[0],$net);
		if (($cp_taxto != $taxold) && ($taxold >0 )) {
			my $factor =  $cp_taxto/$taxold;
			$cp_taxtotals[0] = $cp_taxtotals[0] * $factor;
			$cp_taxtotals[1] = $cp_taxtotals[1] * $factor;
			$cp_taxtotals[2] = $cp_taxtotals[2] * $factor;
		}
	}

     if (defined &Callback::invoice_control) {
		if (Callback::invoice_control(1)) {
			goto end_rabatt;
		}
	 }

# Rabatt 
	if ($net > 0) { ## sind Nettopreise angegeben
		$cp_sumto_netto = $cp_sumto; 
		if ($cp_sumto_netto >= $h_RabattAb) {
			$rabattbetrag =	-$cp_sumto_netto * (1 - $discount);
			$cp_sumto_netto = $cp_sumto_netto * $discount;
			$cp_taxto = $cp_taxto * $discount;
			$cp_taxtotals[0] = $cp_taxtotals[0] * $discount;
			$cp_taxtotals[1] = $cp_taxtotals[1] * $discount;
			$cp_taxtotals[2] = $cp_taxtotals[2] * $discount;
			$rnetto  += $rabattbetrag;
			$rbrutto += $rabattbetrag * ($g_val_add_tax[0] + 100) / 100;
		}
	} else {
		if ($cp_sumto >= $h_RabattAb) {
			$rabattbetrag =	-$cp_sumto * (1 - $discount);
			$cp_sumto = $cp_sumto * $discount;
			$cp_taxto = $cp_taxto * $discount;
			$cp_taxtotals[0] = $cp_taxtotals[0] * $discount;
			$cp_taxtotals[1] = $cp_taxtotals[1] * $discount;
			$cp_taxtotals[2] = $cp_taxtotals[2] * $discount;
			$rnetto = $rabattbetrag / ($g_val_add_tax[0] + 100) * 100;
			$rbrutto = $rabattbetrag; 
		}
	}
end_rabatt:

     if (defined &Callback::invoice_control) {
		if (Callback::invoice_control(2)) {
			goto end_myrabatt;
		}
	 }


#Kundenspezifischer Rabatt (separat ausweisen)
	if ($net > 0) { ## sind Nettopreise angegeben
		$gr = (1 - $my_rabatt/100); ## individual rabatt
		$myrabattbetrag =	-$cp_sumto_netto * (1 - $gr);
		$cp_sumto_netto = $cp_sumto_netto * $gr;
		$cp_taxto  = $cp_taxto * $gr;
		$cp_taxtotals[0] = $cp_taxtotals[0] * $gr;
		$cp_taxtotals[1] = $cp_taxtotals[1] * $gr;
		$cp_taxtotals[2] = $cp_taxtotals[2] * $gr;
		$rnetto  += $myrabattbetrag;
		$rbrutto += $myrabattbetrag * ($g_val_add_tax[0] + 100) / 100;
	} else {
		$gr = (1 - $my_rabatt/100); ## individual rabatt
		$myrabattbetrag =	-$cp_sumto * (1 - $gr);
		$cp_sumto = $cp_sumto * $gr;
		$cp_taxto = $cp_taxto * $gr;
		$cp_taxtotals[0] = $cp_taxtotals[0] * $gr;
		$cp_taxtotals[1] = $cp_taxtotals[1] * $gr;
		$cp_taxtotals[2] = $cp_taxtotals[2] * $gr;
		$rnetto += $myrabattbetrag / ($g_val_add_tax[0] + 100) * 100;
		$rbrutto += $myrabattbetrag;
	}

end_myrabatt:

	if (!FREESHIPPINGCALC! > 0) {
	    if ($net) { ## Netto
			$versandfreigrenze =    $cp_sumto_netto;
		} else {    ## Brutto
			$versandfreigrenze =    $cp_sumto;
		}
	} else {
		$versandfreigrenze =    $zwischensumme;
	}

#	plog "++++++++ wv: $versandfreigrenze cp_sum_to: $cp_sumto cp_sum_to_netto: $cp_sumto_netto  versandbetrag: $versandbetrag  $g_wkprodsum cp_shippingto: $cp_shippingto\n";

	################## versand
	## Kundenspezifische Versandkosten
	if (defined $my_ivalue{XCSHIPPING}) { ## falls Feld definiert und nicht leer
	   if ($my_ivalue{XCSHIPPING} ne "") {
			$h_VersandKBetrag = $my_ivalue{XCSHIPPING};
	   }
	}
	# mit cp_shippingto aus versandkostentabelle (Lieferzone) berechnen
	if (defined($cexXSHIPPING[$#product_id])) { ## XSHIPPING von letztem Artikel (erster Artikel könnte Gutschein aus B2C sein)
		$versandbetrag += versandtabelle($cp_shippingto);
	} else { ## Warenwert entscheidet über Versandkosten aus Lieferzonen
		$versandbetrag += versandtabelle($versandfreigrenze,1);
	}
	if ($freeshipping) {
		my $freeshippingzone = @{$LZ{$gzone_selected}}[3]; # Versandfreiheit
		if ($freeshippingzone) {$versandbetrag = 0;}
	}
#	plog "++++++++versandbetrag: $versandbetrag  $g_wkprodsum cp_shippingto: $cp_shippingto\n";
	
#	plog "++++++++ $versandfreigrenze $h_VersandKBis\n";
	if (!$direktberechnung) { ## keine Standardversandkosten bei Direktberechnung
		$versandbetrag += $h_VersandKBetrag;
	}
	my $disablefree_shipping = @{$LZ{$gzone_selected}}[4];
	if ($net > 0) { ## sind Nettopreise angegeben
		if (!$disablefree_shipping || !$direktberechnung) {
			if (($versandfreigrenze > $h_VersandKBis) || ($cp_sumto == 0)) { $versandbetrag = 0.0 }
		}
		$cp_sumto_netto += $versandbetrag;
		$cp_taxto += $versandbetrag * ($g_val_add_tax[0]/100); # 1.Steuersatz
		$cp_taxtotals[0] += $versandbetrag * ($g_val_add_tax[0]/100); # 1.Steuersatz
		$vnetto = $versandbetrag;
		$vbrutto = $versandbetrag * ($g_val_add_tax[0] + 100)  / 100;
	} else {   
		if (!$disablefree_shipping) {
			if (($versandfreigrenze > $h_VersandKBis) || ($cp_sumto == 0)) { $versandbetrag = 0.0 }
		}
		$cp_sumto += $versandbetrag;
		$cp_taxto += $versandbetrag * (1 - 100/($g_val_add_tax[0] + 100)); # 1.Steuersatz
		$cp_taxtotals[0] += $versandbetrag * (1 - 100/($g_val_add_tax[0] + 100)); # 1.Steuersatz
		$vbrutto = $versandbetrag;
		$vnetto = $versandbetrag / ($g_val_add_tax[0] + 100)  * 100;
	}

	## Kundenspezifische Mindermenge
	if (defined $my_ivalue{XCSVMARKUP}) {
	   if ($my_ivalue{XCSVMARKUP} ne "") { ## falls Feld definiert und nicht leer
			$h_MinderKBetrag = $my_ivalue{XCSVMARKUP};
	   }
	}
	# Mindermenge
	if ($net > 0) { ## sind Nettopreise angegeben
		if (($versandfreigrenze > $h_MinderKBis) || ($cp_sumto == 0)) { $minderbetrag = 0.0 }
		else { $minderbetrag = $h_MinderKBetrag; }
 		$cp_sumto_netto += $minderbetrag;
		$cp_taxto += $minderbetrag * ($g_val_add_tax[0]/100); # 1.Steuersatz
		$cp_taxtotals[0] += $minderbetrag * ($g_val_add_tax[0]/100); # 1.Steuersatz
		$mnetto = $minderbetrag;
		$mbrutto = $minderbetrag * ($g_val_add_tax[0] + 100) / 100;
	} else {   
		if (($versandfreigrenze > $h_MinderKBis) || ($cp_sumto == 0)) { $minderbetrag = 0.0 }
		else { $minderbetrag = $h_MinderKBetrag; } 
		$cp_sumto += $minderbetrag;
		$cp_taxto += $minderbetrag * (1 - 100/($g_val_add_tax[0] + 100)); # 1.Steuersatz
		$cp_taxtotals[0] += $minderbetrag * (1 - 100/($g_val_add_tax[0] + 100)); # 1.Steuersatz
		$mnetto = $minderbetrag / ($g_val_add_tax[0] + 100) * 100;
		$mbrutto = $minderbetrag;
	}

	# variable Zahlungskosten
	$zahlkosten =  0;
	my $zahlart;
	# Falls nur eine Zahlungsart vorhanden ist
	if ($gzahlungsart_selected == $unknown) {$zahlart = 0;} else {
				$zahlart = $gzahlungsart_index;
	}
#	plog "ffffff: $zahlart\n";
	## falls keine Zahlunskosten bis angegeben
	if ($zahlungskostenbis[$zahlart] == 0) {$zahlungskostenbis[$zahlart] = 999999999;}
	
    my $zonenadd; ## Zahlungskostenzuschlag abhängig von Versandzone
	if (($gzone_selected >= 0) && ($gzone_selected < $unknown)) {
	  $zonenadd = @{$LZ{$gzone_selected}}[2];
	}

#	plog "D,zahlart:$gzahlungsart_selected $zahlart $zahlungstext[$zahlart] $zahlungssystemid[$zahlart]\n";

	if ($net > 0) { ## sind Nettopreise angegeben
		if ( ($zahlungskostenbis[$zahlart] < $zwischensumme) || ($cp_sumto_netto == 0)) {$zahlkosten =  0;}
		else { 
			   $zahlkosten = $zahlungskosten[$zahlart] + $zonenadd
			   + $zahlungsprozent[$zahlart] * $cp_sumto_netto/100;
			   $cp_taxto += $zahlkosten * ($g_val_add_tax[0]/100); # 1.Steuersatz
			   $cp_taxtotals[0] += $zahlkosten * ($g_val_add_tax[0]/100); # 1.Steuersatz
			   $cp_sumto_netto += $zahlkosten;
			   $znetto  = $zahlkosten;
			   $zbrutto = $zahlkosten * ($g_val_add_tax[0] + 100) / 100;
		}
	} else {   
		if (($zahlungskostenbis[$zahlart] < $zwischensumme) || ($cp_sumto == 0)) {$zahlkosten =  0;}
		else { 
			   $zahlkosten = $zahlungskosten[$zahlart] + $zonenadd
		       + $zahlungsprozent[$zahlart] * $cp_sumto/100;
			   $cp_taxto += $zahlkosten * (1 - 100/($g_val_add_tax[0] + 100)); # 1.Steuersatz
			   $cp_taxtotals[0] += $zahlkosten * (1 - 100/($g_val_add_tax[0] + 100)); # 1.Steuersatz
			   $cp_sumto += $zahlkosten;
			   $znetto  = $zahlkosten / ($g_val_add_tax[0] + 100) * 100;
			   $zbrutto = $zahlkosten;
		}
	}

	# Netto/Bruttosumme berechnen 
	if ($net > 0) { ## sind Nettopreise angegeben
		$cp_sumto = $cp_sumto_netto + $cp_taxto;
	} else { $cp_sumto_netto = $cp_sumto - $cp_taxto;}


    if (defined &Callback::exclude_zahlart) { ## Zahlarten ausschließen per Angabe der ID
        #main::plog("D, exclude_zahlart before: $g_excludeZahlart\n");
        my %excluded = map { $_ => 1 } split(/\s*,\s*/, $g_excludeZahlart);
		my $tmp = Callback::exclude_zahlart();
        foreach my $id (split(/\s*,\s*/, $tmp)) {
            $excluded{$id} = 1;
        }
        $g_excludeZahlart = join(",", sort(keys(%excluded)));
        #main::plog("D, exclude_zahlart after: $g_excludeZahlart\n");
	}

	if (defined &Callback::invoice_addpos_final) {
#		plog "+++++ is defined invoice_addpos\n";
		&Callback::invoice_addpos_final("main::cp_sumto","main::cp_sumto_netto","main::cp_taxto",$g_val_add_tax[0],$net,
										"main::versandbetrag","main::minderbetrag","main::zahlkosten");
	}
	$ustbetrag =  $cp_taxto;
}

sub versandtabelle {
    my $shippingto = $_[0];
    my $noxshipping = $_[1];
	my $klassenliste = @{$LZ{$gzone_selected}}[1];
	if (length($klassenliste)) {
		if (($gzone_selected >= 0) && ($gzone_selected < $unknown)) {
			my (@pairs) = split(":",$klassenliste);
			foreach $p (reverse(@pairs)) {
				my ($klasse,$zuschlag) = split("-",$p);
				if ($shippingto >= $klasse) {
					return $zuschlag/100; 
				}
			}
		}
	} else { ## direkte Verwendung 
		## nur eine Zone definiert
		if ((!$noxshipping) && (keys(%LZ) == 1)) {
		    my @k = keys(%LZ);
			if (!length(@{$LZ{@k[0]}}[1])) { ## nur wenn keine Zonenstaffel definiert
				# ist direkten Wert verwenden
				return $shippingto/100;
			}
		}
	}
	return 0;	
}


# label für Eintrag (optional)  
sub cart_form {
	my (@clines,$line,$label);
	my $all = $_[1];  # alle Werte aus %FORM
	if (!defined($_[0])) {
		$label = "form";
  		$input =~ s/$pf_KNr=\d+/$pf_KNr=/; ## Kreditkartennummer rausnehmen
        
        !APOSTO_CODE_CARTFORM!
        # aposto - Kreditkarte / ComfortCard
        #if ($input =~ /APOSTO_CARD_NUMBER=([\d\w]+)/) {
        #    my $nr = $1;
        #    if ($input !~ s/APOSTO_CARD_NUMBER=([\d\w]{1})[\d\w]+([\d\w]{3})/APOSTO_CARD_NUMBER=$1***$2/) {
        #        $input =~ s/APOSTO_CARD_NUMBER=[\d\w]*/APOSTO_CARD_NUMBER=***/;
        #    }
        #}   
        #$input =~ s/APOSTO_CARD_CVC=([\d\w]+)/APOSTO_CARD_CVC=***/;
        #$input =~ s/APOSTO_CARD_EXPMONTH=([\d\w]+)/APOSTO_CARD_EXPMONTH=**/;
        #$input =~ s/APOSTO_CARD_EXPYEAR=([\d\w]+)/APOSTO_CARD_EXPYEAR=**/;
        
	} else {
		$label = $_[0];
	}

	my $cart="$temp_cart_dir/$key";
	openCart("<", $cart); 
	@clines = <CART>; closeCart();
	my $i =0;
	my $k;
	my $found = 0;
	my $formdata = "$label$FD";
    if ($all) { # Alle Werte aus %FORM
		foreach my $key (keys(%FORM)) {
			$formdata .= "$key=$FORM{$key}&";
		}
		chop($formdata);
	} else  { ## Nur Werte aus dem letzen POST
		$formdata .= $input;
	}
    foreach $line (@clines) {
 	    $line  =~ s/[\x00-\x1f]//g; ## CR,LF TBAS entfernen 
		## überschreiben
		if ($line =~ /^$label$FD/) {
			$clines[$i] =$formdata;
			$found = 1;
		}
		++$i;
	}
	if (!$found) { ## neu eintragen
		push(@clines,$formdata);
	}
	## update cart
	openCart(">", $cart) 
		||  &ack_sys_err("168 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@clines) {
 		   print CART "$line\n";
	}
	closeCart();
}



sub make_zhash {
	my $zh = $_[0]; # anzeige
	my $vh = $_[1]; # value

 	for (my $c = 1; $c <= $#zahlungstext; ++$c) { ## vorhandene Lieferzonen für Zahlart finden
		# Nicht angemeldete Kunden bekommen nur Zahlungsarten unter 1000 zu sehen
		if ( (($zahlungssystemid[$c] < 1000) || isZahlungsartEnabled($zahlungssystemid[$c])) &&
			!isZahlungsartDisabled($zahlungssystemid[$c],$g_excludeZahlart) ) {  
			for my $x (@{$PZ{$zahlungssystemid[$c]}})  {
	#							plog "+++++++++++ lieferzone: $x\n";
				$zh->{$x} = ${@LZ{$x}}[0];
				$vh->{$x} = ${@LZ{$x}}[6];
			}
		}
	}
}


# Warenkorbdatei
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
	my $plain;
	if ($label eq "_npw") { ## Kein multpart formdata
		$plain = 1;
	}
#	plog "refresh_form: $cart $label\n";
	openCart("<", $cart); 
	my @clines = <CART>; closeCart();
	foreach $line (@clines) {
#		plog "refresh_form: $line\n";
		if ($line =~ /^$label$FD(.*)/) {
			$input = $1;
			split_post_data($plain);
		}
	}
}

sub do_step3_work {

	if (defined $FORM{"$pf_pass\_required"} && !$main::userid) {
		if ($FORM{$pf_pass} ne $FORM{$pf_pass2}) {
			if (!INLINEMESSAGES! == 0) {
				message(lang::get("TEXT403"),lang::get("TEXT401"),0);
			} else {
				$ERR_MESSAGE{$pf_pass} = lang::get("TEXT403");
			}
		}
		if (length($FORM{$pf_pass}) < 5) {
			if (!INLINEMESSAGES! == 0) {
				message(lang::get("TEXT402"),lang::get("TEXT401"),0);
			} else {
				$ERR_MESSAGE{$pf_pass} = lang::get("TEXT402");
			}
		}
				
		# testen, ob User mit dieser Mailadr schon eingtragen ist (login = email) 
		#if (isuserallowed($FORM{$pf_eMail})) { # das liefert unterschiedliche Ergebnisse; je nach Inhalt von NOCOOKIE...
        if (readUser('', $FORM{$pf_eMail})) {
			if (!INLINEMESSAGES! == 0) {
					message(lang::get("TEXT420"),lang::get("TEXT401"),0);
			} else {
					$ERR_MESSAGE{$pf_eMail} = lang::get("TEXT420");
			}
		}

		# Eingabefelder überprüfen
		my $step2template = get_step2template();
		check_order('','','','','',$step2template,1);

				 				
		## Der Benutzername ist die eMail Adresse 
		$FORM{$pf_user} = $FORM{$pf_eMail};
		require Ibouser;
		writeUser();
		dologin();
		# pdescription enthält mit pipe getrennte Werte
		register_new_user_alterorder(split('\|',$pdescription[$PGIDS_PAGEINDEX{'9'}]));

	} else {
		# Eingabefelder überprüfen
		my $step2template = get_step2template();
		check_order('','','','','',$step2template,1);
	}
				
	## Falls nur die Zahlungsart gewechselt wird, nicht speichern
	if (!defined $FORM{'xforwardpage'}) {  ##Aus Schritt 4 kommend werden Kundendaten überschrieben, es sei denn xforwardpage ist gesetzt
		cart_form("_st2"); ## Formulardaten aus step2 speichern
	}
			
	## Lieferzone einstellen
	my $myzone;
	# Zone aus LLKZ wenn noch andere Daten gesetzt sind
	if (length($FORM{'LLKZ'}) &&  length($FORM{LNAME}) &&  length($FORM{LORT})) {
		$myzone = $FORM{'LLKZ'};
	}
	else {
		$myzone = $FORM{'LKZ'};
	}
			
	# Zone setzen, falls vorhanden
	my $id_myzone = -1;
	foreach my $k  (keys(%LZ)) {
		my $zonefilter;
        if (defined &Callback::get_zone_filter) {
            $zonefilter = &Callback::get_zone_filter($k);
        }
        if (($LZ{$k}[5] =~ /$zonefilter/) || !length($zonefilter)) {# nach Eigenschaften filtern
			if (($LZ{$k}[0] eq $myzone) || ($LZ{$k}[6] eq $myzone)) { #0 Langname  #6 isocode
				cart_zone($k);
				$id_myzone =$k;
				last;									
			}
		}
	} 
			
		
			
	## gültige default Zahlart eintragen
	## es ist die erste gültige Zahlart mit kleinster ID
	readZahlungssysteme();
	my @zahlarten = zahlarten_getAvailable({ bAllowUnknown => 0, bAltorder => 1});

	# ist schon eine Zahlart eingetragen
	if (($gzahlungsart_selected != $unknown) && $gzahlungsart_selected) {
		my $zahlart_found;
	    foreach my $pZahlart (@zahlarten) {
            if ($gzahlungsart_selected == $pZahlart->{id} ) {
				$zahlart_found = 1;
				last;
			}
        }
		if (!$zahlart_found) { # Zahlart nicht mehr gültig, weil Zone gewechselt  
			set_default_zahlart(@zahlarten); ## default Zahlungsart festhalten
		}
	} else { ## noch keine Zahlart gewählt
		set_default_zahlart(@zahlarten); ## default Zahlungsart festhalten
	}
}

### myorder ##########################################################################
# order products
sub myorder {

	plog "D,myorder $pgid $key\n";
	
	## Subcatalog bestimmen
	my $subcatid = get_subcat();
	## Alle Seiten lesen
	read_pages($subcatid);
	buildPageArray();
	if (defined($PGIDS_PAGEINDEX{'9'})) { ## altenativer Bestellablauf
		if ($pgid eq "step2") {
			if (get_cart()) {
				my $sum = get_wkprodsum();
				if (($gvoucherinwk) && (($sum - $cp_sumto_wertgs) < $gvoucher_min_order_value/100)) {
					voucher_minimum_not_reached(); return;
				}
			}
			my $step2template = $catalog_home . "/" . $picon[$PGIDS_PAGEINDEX{'9'}];
			# es gibt die Fälle $FORM{ordertype} = 'register_new' oder 'login'

			if ($FORM{'ordertype'} eq 'login') { ## Kunde meldet sich an
				if (dologin() == 1) {
					myshowcart("$step2template");  ## Addressdatenformular anzeigen
					return;
			    } else {
					show(2);  ## Errormessage hinzufügen
                    return;
			    }
			}
			elsif ($FORM{ordertype} eq 'register_new') { ## Neuer Kunde registriert sich
				myshowcart("$step2template");  ## Addressdatenformular anzeigen
				return;
			}
			else {
				cart_get_formvars("st2"); ## Formulardaten aus step2 holen
				
				myshowcart("$step2template");  ## Als Gast einkaufen oder erneuter Aufruf der Seite
				return;
			}
		}
		if ($pgid eq "step3") { ## Zahlunsart wählen

			do_step3_work();

			my $file = get_step3template();
			myshowcart("$file");  ## Zahlungsarten anzeigen
			return;
		}
		if ($pgid eq "step4") { ## Bestellübersicht und Bestellauslösung

			 ## Formulardaten aus step2 holen

			 ## Zahlungsdatem prüfen

			!PAYPAL_CHECKOUT!

			my $step4template = $catalog_home . "/" . $pimage[$PGIDS_PAGEINDEX{'9'}];

			myshowcart("$step4template");  ## Bestellübersicht
			return;
		}
        
        if (!$pgid) {
            ## Absenden der Bestellung aus der Übersichtsseite heraus.
            ## Zumindest nochmal auf requireds prüfen.
            my $step4template = $catalog_home . "/" . $pimage[$PGIDS_PAGEINDEX{'9'}];
			check_order('','','','','',$step4template,1);
        }
	}	

#-------------------------------------------------------------------------------------------------
	require "Ibopay.pm";
	my $do_order_silent = checkcallback();	

#-----------------------------------------------------------------------------------------------------	

	# für Log Ausgabe
	## für Log Ausgabe xxxTiMexxx ist ein Platzhalter für die wirkliche Zeit, die erst beim Schreiben
	## in der Funktion plog eingetragen wird
	$log1 = "$args[1]," .  quotl($host) . "," . "xxx21TiMe34xxx" . "," . quotl($browser) . "," . quotl($FORM{$pf_Anrede}) . ","
	. quotl($FORM{$pf_Vorname}) . ","  . quotl($FORM{$pf_Name}). "," . quotl($FORM{$pf_Firma}) . ","
	. quotl($FORM{$pf_Strasse}) . ","  . quotl($FORM{$pf_PLZ}) . "," . quotl($FORM{$pf_Ort})  . "," . quotl($FORM{$pf_eMail}) . ","
	. quotl($FORM{$pf_Telefon}) . ","  . quotl($FORM{$pf_Fax}) . "," . quotl($FORM{$pf_zahlung}) . "," . quotl($FORM{$pf_LKZ}). ",";
	if ( $FORM{$pf_zahlung} eq "Bankeinzug") {
		$log1 .= quotl($FORM{$pf_Konto}) . "," . quotl($FORM{$pf_BLZ});
	} elsif ($FORM{$pf_zahlung} eq "KKarte") {
		$log1 .= quotl($FORM{$pf_KNr}) . "," . quotl("$FORM{$pf_KGesellschaft} $FORM{$pf_GMonat}/$FORM{$pf_GJahr}");
	} elsif ($FORM{$pf_zahlung} eq "KKarte-mpay24") {
		$log1 .= "--," . quotl($FORM{$pf_KGesellschaft});
	} else {
		$log1 .= "--,--";
	}
	foreach $i (@extusername) { ## benutzerdefinierte Felder Kunden
		$log1 .= "," . quotl($FORM{$i});
	}
	check_order($do_order_silent);
}

sub get_step2template {
	return $catalog_home . "/" . $picon[$PGIDS_PAGEINDEX{'9'}]; 
}

sub get_step3template {
	my $file;
	readZahlungssysteme();
	# index bestimmen
	$gzahlungsart_index = get_zahlungsart_index();

	if (($gzahlungsart_selected != $unknown) && $gzahlungsart_selected) {
		$file = $catalog_home .  "/" . $zahlungstemplates[$gzahlungsart_index];
	}
	else { ## erste gültige Zahlungsart finden
		my $found = 1;		
		for (my $c = 1; $c <= $#zahlungstext; ++$c) {
			# Nicht angemeldete Kunden bekommen nur Zahlungsarten unter 1000 zu sehen
			if ( (($zahlungssystemid[$c] < 1000) || isZahlungsartEnabled($zahlungssystemid[$c])) &&
				!isZahlungsartDisabled($zahlungssystemid[$c],$g_excludeZahlart) ) {  
#				plog "zahlungssystemid: $zahlungssystemid[$c] $zahlungstext[$c] $#zahlungstext\n";
				for my $x (@{$PZ{$zahlungssystemid[$c]}})  {
					if ($x == $gzone_selected) {
				 		if ((!$my_ivalue{'ZALZLOCK'}) || ($gzahlungsart_selected == $zahlungssystemid[$c])) { 
							$found = $c;
							goto ende_zahlart_finden;
						}
					}
				}
			}
		}
		ende_zahlart_finden:
		$file = $catalog_home .  "/" . $zahlungstemplates[$found];
	}
	return $file;
}


## erste gültige Zahlungsart eintragen
sub set_default_zahlart {
	my @zahlarten = @_;
    
    ## Falls es keine Lieferzonen gibt wird das Hash %PZ nicht geschrieben.
    ## Wenn dann noch die Zahlart mit ID=1 inaktiv ist oder nicht existiert kommt es unter Umständen zu Scriptfehlern.
    if (!%PZ) { # defined is deprecated
        if (scalar(@zahlarten)) { ## Erste definierte Zahlulngsart eintragen sofern vorhanden
            cart_zahl($zahlarten[0]->{id});
            return;
        }
        ## Es konnte keine Standard Zahlungsart bestimmt werden
        return;
    }
    
    
	my $zafound = 1;
	foreach my $def_zahlart (sort({$a <=> $b} keys(%PZ))) {
			foreach my $za (@zahlarten) {   ## nur für den Händler freigegebene Zahlungsarten
#				plog("def_zahlart: $def_zahlart za:$za->{id}\n");
				$zafound = 0;
				if ($za->{id} == $def_zahlart) {  ## Erste Zahlart die matched
					$zafound = $def_zahlart;
					last;
				}
		}		
		if ($zafound) { last; }
	}
	cart_zahl($zafound);
}	


sub CheckZahlungsdaten() {
    # Zahlungsart überprüfen
	#__zahlungsdaten__
	my $invoice = $FORM{$pf_zahlung};

	if ($zahlungsdaten_allready_checked) { return; }
	$zahlungsdaten_allready_checked = 1;

	if (($invoice eq "kostenlos") && ($cp_sumto > 1.0)) {
		plog "E,",$log1,$log2,"\n";
		message(lang::get("TEXT015"),lang::get("TEXT014"),0);
	}
    
    my $handled = 0;
    
    if (!$handled && ($invoice eq "KKarte")) {
        my $bIsChecked = 0;
        my $posh_user = '!POSH_USER!';
        my $posh_pass = '!POSH_PASS!';
        my $currency = '!PSCCURENCY!';
        
        readZahlungssysteme();
        
        !POSH_CODE!
        
        # Prüfung wurde duchgeführt. Also handled-Flag setzen und die nachfolgenden Prüfungen nicht mehr durchführen
        if ($bIsChecked) { $handled = 1; }
    }
    
	if (!$handled && $invoice eq "SEPALastschrift") {
		require "Ibolib.pm";
    	if (!Ibolib::is_iban_invalid($FORM{$pf_IBAN})) { $zerr=0;} else {$zerr=1; $ERR_MESSAGE{$pf_IBAN} = lang::get("TEXT017");}
   		if (!Ibolib::is_bic_invalid($FORM{$pf_BIC})) { } else {$zerr += 2; $ERR_MESSAGE{$pf_BIC} = lang::get("TEXT017");}
    	if (($zerr) > 0) {	   
    		plog "E,",$log1,$log2,"\n";
    		if (!INLINEMESSAGES! == 0) { ## im Formular
    				message(lang::get("TEXT017"),lang::get("TEXT014"),0);
    		}
    	}
		$invoice .= "\nIBAN:". $FORM{$pf_IBAN} ."\nBIC:". $FORM{$pf_BIC};
		$FORM{$pf_Konto} = $FORM{$pf_IBAN}; # In den alten Feldern merkens
		$FORM{$pf_BLZ} = $FORM{$pf_BIC};
	}
	if (!$handled && $invoice eq "Bankeinzug") {
        my $bIsChecked = 0;
        
        my $easykonto_user = "!EKUSER!";
        my $easykonto_pass = "!EKPASS!";
        
        readZahlungssysteme();
        
        !EKCODE!
        
        if (!$bIsChecked) { ## falls Prüfung nicht durchgeführt wurde oder nicht aktiviert wurde
    		if ($FORM{$pf_Konto} =~ /^\d{5,12}/) { $zerr=0;} else {$zerr=1;	$ERR_MESSAGE{$pf_Konto} = lang::get("TEXT017");}
    	    if ($FORM{$pf_BLZ} =~ /^\d{8,8}/) { } else {$zerr += 2; $ERR_MESSAGE{$pf_BLZ} = lang::get("TEXT017");}
    		if (($zerr) > 0) {	   
    			plog "E,",$log1,$log2,"\n";
    			if (!INLINEMESSAGES! == 0) { ## im Formular
    				message(lang::get("TEXT017"),lang::get("TEXT014"),0);
    			}
    		}
        }
		$invoice .= "\nBLZ:". $FORM{$pf_BLZ} ."\nKNR:". $FORM{$pf_Konto};
	}
	if (!$handled && $invoice eq "KKarte") {
        require "Ibopay.pm";
		if (!&TesteKarte($FORM{$pf_KNr},$FORM{$pf_KGesellschaft})) {
			plog "E,",$log1,$log2,"\n";
			$ERR_MESSAGE{$pf_KNr} = lang::get("TEXT019");
			if (!INLINEMESSAGES! == 0) { ## im Formular
				message(lang::get("TEXT019"),lang::get("TEXT014"),0);
			}
		}
		$invoice .= "\nKartenTyp:".$FORM{$pf_KGesellschaft}."\nKartennummer:". $FORM{$pf_KNr};
		$invoice .= "\nGültigkeit:" . $FORM{$pf_GMonat} ."/" . $FORM{$pf_GJahr};
	}
    
    return $invoice;
}

sub check_order {
	my $do_order_silent = $_[0]; ## keine interaktive Bestellung
	my $actiontemplate = $_[1];  ## xml-template für Aktion
	my $create_no_user = $_[2];  ## keinen Benutzer anlegen 
	my $no_mails = $_[3]; ## keine Mails senden, bedeutete auch keine Bestellung !
	my $atype = $_[4];    ## type der Aktionsnachricht (0 == Standardbestellung)
	my $form_template = $_[5]; ## Vorlage Bestellformular
	my $donot_count_formkeys = $_[6]; ##Nicht die Anzahl der Formularfelder zählen. Bei alternativer Bestellvorgang Fehler wenn Zahlungsart gewählt wird, da nur ein Formularelement vorhanden ist.

    $zahlungsdaten .= CheckZahlungsdaten() ."\n";
    
    if (defined &Callback::check_order) {
        my %userdefinedErrors = &Callback::check_order($form_template, $do_order_silent, $atype, $actiontemplate, $no_mails);
        foreach my $error (keys(%userdefinedErrors)) {
            $ERR_MESSAGE{$error} = $userdefinedErrors{$error};
        }
    }
    
#email überprüfen
    my $email_required = $pf_eMail . "_required";
    # nicht Testen wenn auch  Email_required nicht im Formular und eMail leer ist 
    # bei Fehlermeldung bezgl. email ebenfalls nicht testen 
    if ( ((length($FORM{$email_required})) || (length($FORM{$pf_eMail}))) && !length($ERR_MESSAGE{$pf_eMail} )) {
		if (!CheckEmail($FORM{$pf_eMail})) {
				plog "E,021,",$log1,$log2,"\n";
				$ERR_MESSAGE{$pf_eMail} = lang::get("TEXT021");
				if (!INLINEMESSAGES! == 0) { ## im Formular
					message(lang::get("TEXT001"),lang::get("TEXT021"),0);
				}
		}
    } else { ## mindestens zwei Felder, wenn schon keine eMail Adresse wg. SPAM
       if (keys(%FORM) < 2 && $donot_count_formkeys != 1) { ## Bei alternativer Bestellvorgang step 3 und 4 überspringen
				plog "E,002,",$log1,$log2,"\n";
				message(lang::get("TEXT001") . " (726)",lang::get("TEXT002"),0);
       }
	}
	if (keys(%ERR_MESSAGE) > 0) {
		my $mlinemsg;
		foreach my $e (keys(%ERR_MESSAGE)) {
			$mlinemsg .= "<p>$ERR_MESSAGE{$e}</p>";
		}
		plog "E,form,$log1,$mlinemsg\n"; ## log abschliessen
		if (!INLINEMESSAGES!) { ## im Formular
			## $secure muss bei https gesetzt sein
			myshowcart($form_template,'',0,'','','','',1); ## Keine Bestellhinweise
			if (length($form_template)) {exit;} ## bei Formularen des alternativen Bestellablaufs hier beenden
		 } else { ## als eigene Seite
			message("$mlinemsg",lang::get("TEXT001"),0);
		}	
	} else { 
		if (!length($form_template)) { ## im Bestellformular keine Bestellung auslösen
			&do_order($do_order_silent,$actiontemplate,$create_no_user,$no_mails,$atype); ## Return für Logfile
			if (defined &Callback::post_order_handler) {
				Callback::post_order_handler($do_order_silent,$actiontemplate,$create_no_user,$no_mails,$atype);
			}
		}
	}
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
	if (/__$pm_imp\__/) {$ln =~s/__$pm_imp\__/$h_impressum/;}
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
#{"saferpay-windows,9229},
#{"worldpay,2202},
#{"paypal",3791},
#{"",0}


sub cart_zahl {
	my $k = $_[0];  ## zahlungsindex
#	plog "write zahl |$key|" . $FD . $k . "\n";
	if ($#zahlungstext == 1) { $k = $zahlungssystemid[1];} ## genau eine Zahlart
	$gzahlungsart_selected = $k;

	# index bestimmen
	$gzahlungsart_index = get_zahlungsart_index();

	cart_write_var("zahl",$k);
}


####chgzahl##########################################################
# Zahlungsart wir geändert
sub mychgzahl {
    my $silentcommerce = $_[0]; # 0 aus Shop, 1 = silentcommerce
    
#	plog "mychgzahl |$key|" . $FD . $FORM{'zahlartwert'} . "\n";
	cart_zahl($FORM{'zahlartwert'});
	
    return if ($silentcommerce);
    
    if ($FORM{'xforwardpage'} eq 'orderstep3') {
		$pgid = 'step3'; myorder();		
	} else {
		myshowcart(6); ## Warenkorb   
	} 
}

# Lieferzone
sub cart_zone {
	my $k = $_[0]; 
	if ($k == -1) { ## anonymer User
	    if ($#lzorder != 0) { return; } ## nicht genau eine Zone
	}
    if ($#lzorder == 0) { $k = 1;} ## genau eine Zone
 	cart_write_var("zone",$k);
    $gzone_selected = $k;
}

sub mychgzone {
    my $silentcommerce = $_[0]; # 0 aus Shop, 1 = silentcommerce
	if (length($FORM{'zone'})) {
		cart_zone($FORM{'zone'});
		cart_zahl($unknown); ## Zahlart ist jetzt wieder undefiniert
	}
    if ($silentcommerce) {
        $main::TMP_BUFFER_CHGZONE = "";
        
        myshowcart("$catalog_home/$template[$PGIDS_PAGEINDEX{6}]", "", "", "TMP_BUFFER_CHGZONE", 0, 0, 0, 0);

    } else {
        myshowcart(6);   
    }
}

##currency
sub cart_currency {
	my $k = $_[0];  ## Währungs-Index
	cart_write_var("curc",$k);
	$g_currencyid = $k;
}

##############################################################################
sub killOldCarts() {

	my $sPath = $temp_cart_dir; 			## rel. Pfad zum Warenkorb
											## ausgehend von 	
	my $sFileName = "";						## Name der aktuell geprüften Datei
	my @aAttr = ();							## Zwischenspeicher fuer Fileattribute
	my $lLastMod = 0;						## Zeitstempel der letzten Dateiänderung
	my $lifetime = (!LIFEDAYS!*24*60*60);
	if (!$lifetime) {return;}               ## bei 0 Funktion aus 
	my $lLimitTime = time() - $lifetime;
							
	my $cnt;
	opendir(FILES,"$sPath") || &ack_sys_err("307 can not open dir $sPath $!\n"); 
	while ($sFileName = readdir(FILES)) {
		$_ = $sFileName;

		# Der Dateiname sollte nur aus Ziffern, und min. 
		# aus 6 Zeichen bestehen

		if (/\d{6}\d*/) {
			@aAttr = stat "$sPath/$sFileName";
			$lLastMod = $aAttr[10]; ## modification Timestamp
			# Auftragsdatei loeschen, sofern definierte Frist abgelaufen ist
			if ($lLastMod < $lLimitTime) {
				$cnt += unlink "$sPath/$sFileName";
			}
		}	
	}
	closedir(FILES);
	plog "D,kill old carts: $cnt in $sPath\n";
    truncateShoplog(int('!DB_SHOPLOG_MAXLEN!') || 250000);						
}


### mylogin ##########################################################################
# login as user
sub mylogin {
	my $page;
	($page = $args[0])  =~ s/login//; ## wirkliche pgid ermitteln
	if (($page =~ /^d+$/) || (length($page) == 0)) { # eine Seitennummer oder nichts
		show(dologin($page));
		ssp::trace("dologin standard $page");
	} else {
		my $goto = dologin();
		ssp::trace("dologin okay goto $goto");
		if ($goto == 2) { ## falsches login
			show(2);
		} else { ## nach login kommt ein Kommando
			if (!($args[0] =~ /logoff/)) {
				$args[0]  =~ s/login//;
				ssp::trace("dologin replace with args $args[0]");
				goto parse_commands;
			} else {
				show(1);
			}
		}
	}
}

sub dologin {
	my $user = trans3($FORM{'user'});
	my $pass = trans3($FORM{'pass'});
	my $page = $_[0];
    
	if ((!length($user)) || (!length($pass))) {
		plog "D, Felder leer: |$user| angeg. Passwort: |$pass|\n"; 
		cart_user(-1);
		return 2;	
	}


    ## Passwort nach md5 wandeln
    if ($main::gMD5PWD) {
        require "Ibolib.pm";
        ## NICHT $pass benutzen! Das Passwort wurde OHNE trans3 erzeugt.
        $pass = Ibolib::make_md5($main::gMD5PWD_SALT . $FORM{'pass'});
    }
	

	# gibt es einen Vertreter, der sich als Benutzer mit einem sepz. Password
	# anmelden kann ?
	readUser("","","",$pass);
	my $proxylogin = $u_login[0];
	my $proxyemail = $u_email[0];
	my $proxysubcat = $u_subcatid[0];
	my $proxyhid =   $u_haendlerid[0];
	readUser($user);  ## Benutzerdaten einlesen
#	plog "D,proxy $XCPROXY[0],$proxylogin\n";  
	if (defined $XCPROXY[0]) { ## Eingrenzung des Proxies
		if (!($XCPROXY[0] =~ /$proxylogin/)) {
			$proxylogin = "";
		 }
	}
	if ((defined $XCOBYPROXY[0]) && length($proxylogin)) { ## Welcher Proxy hat bestellt ?
		if ($u_email[0] eq "") {
            $u_email[0] = $proxyemail;
        }
        # Kundendaten werden jetzt beibehalten, andernfalls würden ja zb falsche Preise verwendet
        #$u_subcatid[0] = $proxysubcat; ## Subkatalog des Proxies
		#$u_haendlerid[0] = $proxyhid; ## Händlerid des Proxies
		$XCOBYPROXY[0] = $proxylogin;
		plog "D,XCOBYPROXY:  $XCOBYPROXY[0] $u_email[0]\n";
	}

	my $pfound = 0;
	my $hfound = 0;
    
	get_cart();
	my $lin = $u_login[0];
	plog "D,login $user $lin $u_haendlerid[0] $h_id pass: $pass $u_passwd[0] proxy:$proxylogin ". (defined $XINACTIVE[0] ? "inactive:$XINACTIVE[0]" : '') ."\n";
	if (uc($lin) eq uc($user)) {
		if ( ($pass eq $u_passwd[0]) || (length($proxylogin)) || sociallogin() ) { 
            $pfound  = 1;
            
            if ((defined $XINACTIVE[0]) && length($XINACTIVE[0]) && $XINACTIVE[0] ne ('0')) {
                message(lang::get("TEXT240") || 'Dieser Account ist momentan deaktiviert');
                # return; erfolgt in message per goto
            }
            
			if ("!HDLWERLB!") {## Wechsel des Händlers erlauben
				cart_haendler($u_haendlerid[0]);
				$hfound =1; 
			} else {
				if ( ($h_id == $u_haendlerid[0]) || ($u_haendlerid[0] == -1) ) 
				{ ## händler muss passen oder -1 sein oder user nicht angemeldet
					$hfound =1; 
				}
			}
		}
	}

	plog "D,login cart user $FORM{'user'} $hfound $pfound $called_by_cgi\n";
	if (($pfound) && ($hfound)) {

		$userid = $u_login[0];
	my $t = time();
    my $sqlstr  = "UPDATE $t_usr SET\
		$usqlstr\
		XLOGIN = $t WHERE LOGIN='" . qdb($userid) . "'";
	my $sth=$dbh->prepare($sqlstr); 
#	plog "1:updateUser $sqlstr \n";
	$sth->{'ChopBlanks'} =1;
	$sth->execute();

	
# Im Login Formular kann ein Häckchen "eingeloggt bleiben" sein
# Dafür muss es hidden Input mit dem Namen enable_stay_logged geben
# Aufgrund des Wertes der Checkbox stay_logged wird dann NOCOOKIE negiert
# und in die DB geschrieben

		if ($FORM{'enable_stay_logged'}) {
			if ($FORM{'stay_logged'} == 1) {
				if (exists $my_ivalue{'NOCOOKIE'}) {
					$my_ivalue{'NOCOOKIE'} = "0";
					$NOCOOKIE[0] = 0;
					exec_sql_log("UPDATE $t_usr SET NOCOOKIE = '0' WHERE LOGIN  = '$userid'");  	
				}
			} else {
				if (exists $my_ivalue{'NOCOOKIE'}) {
					$my_ivalue{'NOCOOKIE'} = "1";
					$NOCOOKIE[0] = 1;
					exec_sql_log("UPDATE $t_usr SET NOCOOKIE = '1' WHERE LOGIN  = '$userid'");  		
				}
			}
		}
		cart_user(0); ## mit Index 0
		if ($called_by_cgi) {
			if ( (!$do_not_print_content) && isuserallowed($u_login[0]) ) {
				print "Content-type: text/html\n";
				require Ibolib;
                
                my $pwd = "";
                if ($main::gMD5PWD) {
                    # Das Passwort ist in der DB schon verschlüsselt hinterlegt.
                    $pwd = $u_passwd[0];
                } else {
                    $pwd = Ibolib::make_md5($u_passwd[0]);
                }
				my $cdata = $u_login[0] . "|" . $pwd;
#				my $expi = Ibolib::expires("!EXPIRES!");
#				plog "+++++++$expi\n";
				print "Set-Cookie: SHOPPILOT_USERID=$cdata; path=/; expires=" . Ibolib::expires("!EXPIRES!") . "\n";
				$do_not_print_content = 1;
			}
		} # ok
#		plog "D1,gsubcat_selected $gsubcat_selected $my_subcatid\n";
		if (!length($page)) { $page = 1; } ## keine Seitennummer angegeben	

#		plog "D3, page $page gsubcat_selected $gsubcat_selected $my_subcatid\n";
		return $page;
	} else {
	    # fehler
		if (!$pfound) {
			plog "D, ungültiges Login: $user angeg. Passwort: $pass\n"; 
		} else {
			plog "D, Login falscher Händler: $user , zugeordneter Händler:$h_id gewünschter: $u_haendlerid[0]\n"; 
			$FORM{$pm_userhid}=$u_haendlerid[0];
		}
		cart_user(-1);
		return 2;	
   }
}

# Callback zum Einloggen per Facebook etc.
sub sociallogin {
	plog "sociallogin\n";
	my $ret = -1;
	if (defined &Callback::social_login) {
        $ret = &Callback::social_login();
	} else {
		plog "D, Callback::social_login not found\n";
	}
	if ($ret >= 0) {return 1;}
	else {return 0;}
}

sub cart_voucher {
    !NOAUTOCARTVOUCHER!
	my @vouchers = read_voucher();
#	plog("read_voucher");
    if (scalar(@vouchers)) {
        $FORM{'directItem'} = join(':', @vouchers);
        myplacecart(1); ## silent
        undef $cart_prod_count; ## WK neu einlesen
        ## keine weitere Direktbestellung
        undef $FORM{'directItem'}; undef $FORM{'directCount'};
    }
}

sub cart_haendler {
	my $h = $_[0];  ## haendlerid
	my @chlines;
	readHaendler($h);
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

#	plog "D,cart_haendler $merchline";
	open_new_cart($cart,167);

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
	closeCart();

	## update cart
	openCart(">", $cart) 
		||  &ack_sys_err("68 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@chlines) {
		   print CART "$line";
	}
	closeCart();
}

#
# k== 0 User das erstemal in den WK oder Userdaten aktualisieren
# k==-1 leeren User eintragen
sub cart_user {
	my $k = $_[0];  ## userindex
	my $userline;
	my @culines;
#	plog "cart_user |$userid|$k\n";
	if ($k == -1) {
		 $userline = "user" .
				"$FD$FD$FD$FD" .
				"$FD$FD$FD$FD".
				"$FD$FD$FD$FD" .
				"$FD$FD$FD$FD" .
				"$FD$FD$FD\n";
				cart_zahl($unknown);
				cart_currency(0);
				cart_zone(-1); ## für nicht angemeldete User 
	} else { 
			if ($u_subcatid[$k] == -1) { ## Subkataloge vom Händler übernehmen
				$my_subcatid =$h_subcatid;
			} else {
				$my_subcatid = $u_subcatid[$k];
			}
#			plog "cart_user:$u_subcatid[$k] $my_subcatid $h_subcatid -------\n";

   		    $userline = "user" .
				"$FD$u_anrede[$k]$FD$u_vorname[$k]$FD$u_name[$k]$FD$u_firma[$k]" .
				"$FD$u_ort[$k]$FD$u_PLZ[$k]$FD$u_strasse[$k]$FD$u_email[$k]".
				"$FD$u_tel[$k]$FD$u_fax[$k]$FD$u_LKZ[$k]$FD$u_login[$k]" .
				"$FD$u_passwd[$k]$FD$u_rabatt[$k]$FD$u_haendlerid[$k]$FD$u_subcatid[$k]" .
				"$FD$u_kundennr[$k]$FD$u_pfaktor[$k]$FD$u_ctype[$k]";
#				plog "-------@extusername\n";
				foreach $i (@extusername) {
					$userline .= $FD . $$i[$k];
					$my_ivalue{$i} = $$i[$k];
#					plog "---$i---$userline\n";
				}
				$userline .= "\n";
#				plog "-------$userline\n";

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


				$my_kundennr = $u_kundennr[$k];
				$u_pfaktor[$k] =~ s/,/\./; # evtl Komma entfernen
				$my_pfaktor =  $u_pfaktor[$k];
				$my_ctype = $u_ctype[$k];
# Falls Zahlungsart als benutzerdefiniertes Feld vorhanden
				if (length($ZAHLUNGSART[0])) {cart_zahl(getdefaultZahlungsart($ZAHLUNGSART[0]));}
				else {cart_zahl($unknown);} 
				if (length($LIEFERZONE[0])) {cart_zone($LIEFERZONE[0]);}
				else {cart_zone($unknown);}
				if (length($WAEHRUNG[0])) {cart_currency($WAEHRUNG[0]);}
				else {cart_currency(0);} 
	}
	
	
	
	# richtigen Subcat einstellen
	my (@s) = split(":",$my_subcatid);
    
    # Das muss raus um saubere Sprachwechsel per Subkatalog zu ermöglichen.
    # Zb wenn der Kunde en, de, fr eingetragen hat und beim Händler de, en, fr eingetragen ist, soll der Kunde entsprechend seiner Einstellung den en-Subkat sehen und nicht im de-Subkat verbleiben!
    # Ausnahme: Kundendatenänderungen!
    # Da hat der Kunde evtl. schon einen von mehreren bei ihm eingetragenen Subkatalogen gewählt (zb in mehrsprachigen Shops)
    # Der soll dann hier auch erhalten bleiben.
    if ($main::FORM{_keepSubcat}) { # wird in udc_chguserdata gesetzt
        foreach my $subc (@s) {
        	if ($gsubcat_selected == $subc) {
        		## Subcat kann erhalten bleiben, da er bei den erlaubten Subcats ist
        			goto ende_subcatsuche;
        	}
        }
    } else {
        # Wunsch-Subkatalog aus benutzerdef. Kundenfeld
        if (defined($my_ivalue{XDEFSUBCAT})) {
            my $requestedSubcat = $my_ivalue{XDEFSUBCAT};
            
            if ($requestedSubcat) {
                # Prüfen, ob der angegebene Subkatalog gültig ist
                foreach my $subc (@s) {
                    if ($requestedSubcat == $subc) {
                        # gewünschter Subkatalog ist gültig.
                        $gsubcat_selected = $requestedSubcat;
                        goto ende_subcatsuche;
                    }
                }
            }
        }
    }
    
	## evtl. neuer Subkatalog
	$gsubcat_selected = $s[0] || $gsubcat_selected;
    
ende_subcatsuche:    
    
    ## Damit die korrekten Texte aus den isl's verwendet werden falls der Subkatalog gewechselt wird.
    $main::lng = $main::SCATLANG[$gsubcat_selected - 1] || "0";					

#	plog "D2, page $page gsubcat_selected $gsubcat_selected $my_subcatid\n";
	## Änderung speichern		
	cart_write_var("subc",$gsubcat_selected);

	
	$cart=$temp_cart_dir . "/" . $key;
	open_new_cart($cart,65);
	
	my $userfound = 0;
	while (<CART>) {
		if (/^user/) {
			$userfound = 1; 
# falsches Login eines schon eingetragenen Users
# soll Usereintrag im Warenkorb nicht verändern.
			if ($k == -1) {
			  closeCart(); 
			  return;
			}
			$_ = $userline;
		}
		push(@culines,$_);
	}
	if (!$userfound) {
		push(@culines,$userline);
	} 
	closeCart();

	require Ibouser;
	if (get_user_flag("XCSTORE")) {
		push(@culines,restore_cart_data($u_login[$k],$key,));
#		plog "restore_cart_data $u_login[$k],$key -------\n";
		undef $cart_prod_count; ## Neu Einlesen des WK erzwingen
	}

	## update cart
	openCart(">", $cart) 
		||  &ack_sys_err("68 $cart doesn't exist and I can`t create it $!\n"); 
	foreach $line (@culines) {
		   print CART "$line";
	}
	closeCart();
}


### mychgcart ##########################################################################
# change produkt count in cart
sub mychgcart {
    my $silentcommerce  = $_[0]; # 0 aus Shop, 1 = silentcommerce
	
    my @cclines;
	my @newlines;


    $cart=$temp_cart_dir . "/" . $key;
	openCart("<", $cart) 
    || openCart(">", $cart) 
    || &ack_sys_err("67 $cart doesn't exist $!\n"); 
	@cclines = <CART>; closeCart();

	read_sspfile("stdplacecart.ipl");

	my $index = 0;
	my $found = 0;
	## increment count of existing Produkts
    foreach $line (@cclines) {
	  chomp($line);
      my @tokenc = split( /$FD/, $line,-1); ##Leere Felder am Ende berücksichtigen
#	  plog "mmmm $prod -- $anz -- $line -- $FORM{$prod} $FORM{'posindex'}\n";
	  if ($tokenc[0] eq "ord0") {
		  my $anz = $FORM{$prod};
		  if ($tokenc[1] eq $prod) { ## produkt gefunden
			if (defined($FORM{'posindex'})) {
				if  ($FORM{'posindex'} ==  $index) {$found = 1;}
		 	}
		 	else { $found = 1; } ## keine gleichen Artikelnummern möglich
		 	if ($found == 1) { 
				if ($anz > 0) {
					my $lagermenge;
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
					# Gutscheine
					if ($prod =~ /^$KZGS/) {$collbs = "STAFP2"; $scollbs== "STAFP2";}
					$prod = is_item_valid($prod,$collbs,$scollbs,\$lagermenge);
					#plog "---xxx $prod $lagermenge $anz\n";
					if (length($prod)) {	   
						# Gutscheine nur einmal in den WK
						if ($prod =~ /^$KZGS/) {$anz = 1;}
					   	if ($lagermenge =~ /[-|\d]+/) { ## leerer Lagerbestand wird nicht ausgewertet
 							if($anz > $lagermenge) {
 								$anz = $lagermenge;
 								$ERR_MESSAGE{'LBSAUTO'} = lang::get("TEXT250");
 							}
 						} 
 						$prod = $tokenc[1]; # wg. is_item_valid
 						my $line = "ord0$FD$tokenc[1]$FD$anz"; ## Rest wieder anfügen
						# Preis ändern
						if (defined $FORM{"p\__$prod"}) {
							$tokenc[3] = $FORM{"p\__$prod"};
						}
						$line .= "$FD$tokenc[3]"; # custom price

						my $c = 0;
						if ($#tokenc >= 4) {
							foreach my $t (@tokenc[4..$#tokenc]) 
							{ 
# NAME__$xarticle zusätzliche Artikelangaben, NAME = Benutzdef. Feld in Auftrag-Positionen (optonal)
								my $n = $extorderposname[$c];
								if (defined $FORM{"$n\__$prod"}) {
									$line .= "$FD" . $FORM{"$n\__$prod"}; # custom changed
								} else {
								    $line .= "$FD$t"; # no change
								}
								++$c; 						
							 }
						}
                        if (defined &Callback::on_changecart) {
                            $line = &Callback::on_changecart($line);
                        }
                        push(@newlines,$line) if ($line);
					}
				} ## Anz == 0 nicht pushen
		     }
		  }
		  ++$index;
	  }
	  if ($found == 0) { push(@newlines,$line); } ## nicht betroffen
	  $found = 0;
	}

	## update cart
    openCart(">", $cart) 
		||  &ack_sys_err("68 $cart doesn't exist and I can`t create it $!\n"); 
        foreach $line (@newlines) {
		   print CART "$line\n";
		}
	closeCart();
	undef ($cart_prod_count); ## wk soll neu gelesen werden
    
    ## Bei silentcommerce nichts ausgeben.
    ## Damit lässt sich zb mychgcart in Ajax per Direktaufruf durchführen.
    if ($silentcommerce != 1) {
        myshowcart(6);
    }
}


### mydelwk ##########################################################################
# loesche Warenkorbinhalt, aber andere Infos erhalten
sub mydelwk {
	my $silent = $_[0];

	my @pclines;
    $cart=$temp_cart_dir . "/" . $key;
	openCart("<", $cart); 
	while (<CART>) {
		push(@pclines,$_);
	}
	closeCart();
    openCart(">", $cart); 
 	my $dowrite = 0;
	foreach $line (@pclines) {
		@token = split( /$FD/, $line);
		if (defined &Callback::change_mydelwk)
			{ $dowrite = &Callback::change_mydelwk(\@token); }
		else
			{ $dowrite = ($token[0] ne "ord0"); }
		if ($dowrite) {
			print CART "$line";
		}
	}
	closeCart();
#	plog "xxxx $cart loeschen\n";
	undef ($cart_prod_count); ## wk soll neu gelesen werden
	if (!$silent) {
		myshowcart(6);   
	}   
}


### myplacecart ##########################################################################
# place produkt into cart
sub myplacecart {	
	my $silentcommerce = $_[0]; # 0 aus Shop, 1 = silentcommerce
	my $myprod = $_[1];
	my $is_ajax = $_[2];
    my @pclines;
	my @pcid;
	my %PCCOUNT=();
	my %PCCUSTPRICE=();
	my $testitemvalid = 1;

    $cart=$temp_cart_dir . "/" . $key;
    
    ## Wk ggfls anlegen
    open_new_cart($cart,166);
	closeCart();

#	plog "+++++-myplacecart $myprod $FORM{'directItem'}, $FORM{'directCount'}\n";

	read_sspfile("stdplacecart.ipl");
    
    ## Wk erst jetzt einlesen
    ## Nur so können in der stdplacecart.ipl noch Daten im WK modifiziert werden, zb per cart_write_var
    open_new_cart($cart,166);
	while (<CART>) {
		push(@pclines,$_);
	}
	closeCart();

	my $updates=0; my $k=0;

	if ( length($myprod) && ($ENV{'REQUEST_METHOD'} eq 'GET') ) { # Ein Artikel über GET
#	if ( length($myprod) ) { # Ein Artikel über GET oder __xformcart__ pagetype(2)
 		## increment count of existing Produkts
		$testitemvalid = 1;
		$myprod =~ s/(.+):(\d+)$/$1/; ## Anzahl nach dem : 
		my $count = $2;
		my $masterprod = $myprod;
		$PCCOUNT{$masterprod} = $count;
		push(@pcid,$myprod);
	}

	## über Form oder GET abgeschickt / Direkteingabe
	# Es können mehrer Artikel durch : getrennt angegeben werden
	# $FORM{directItem} = 'itemid1:itemid2'
	# $FORM{directCount} = '1:5'
	if ($FORM{'directItem'}) {    
		$testitemvalid = 1;
        
        my @itemids = split(/:/, $FORM{directItem});
        my @counts = split(/:/, $FORM{directCount});
        
        for (my $i = 0; $i < scalar(@itemids); $i++) {
            
            $myprod = $itemids[$i];
            $myprod =~s/ $//; ## Leerzeichen am Ende entfernen
            my $count = (scalar(@counts) > $i ? $counts[$i] : 1);
    #		plog "--- $myprod , $count\n";
            if ($count <= 0) {$count  = 1;} # default
            $PCCOUNT{$myprod} = $count;
            push(@pcid,$myprod);
        
        }
	}
	elsif ($ENV{'REQUEST_METHOD'} eq 'POST') { # multiplacecart ueber FORM

#       a__$xarticle   Anzahl
#       p__$xarticle   Artikelpreis (optonal, nur bei externen Verkäufen z.B. Ebay)
#       NAME__$xarticle zusätzliche Artikelangaben, NAME = Benutzdef. Feld in Auftrag-Positionen (optonal)
#		l1__$xarticle  Eigenschaft 1 als Index (0-n) (optonal)
#		l2__$xarticle  dito Eigenschaft 2 (optonal)
#       v__$xarticle   Variantenartikelnummer (nur für Listbox oder Radiobutton)

# keine Vorbelegung ueber URL -> loeschen 
		 @pcid = ();
		 %PCCOUNT=();

		my ($mykey,$myvalue);
		my $afound = 0;
		while (($mykey,$myvalue) = each %FORM) {
#			plog "+++++ $mykey --> $myvalue\n";
			if ($mykey =~ /^a__/) {
				if (($myvalue > 0)  && ($mykey =~s/^a__//)) { ##nur bei positiver Anzahl 
					$afound = 1;
					push(@pcid,$mykey);
					$PCCOUNT{$mykey} = $myvalue;
					$PCCUSTPRICE{$mykey} = $FORM{"p__$mykey"};
					foreach my $n (@extorderposname) {
						${"custom_$n"}{$mykey}=$FORM{"$n\__$mykey"};
					}					
				}
			}
		}
		if (!$afound) { # Pagetype 2 ohne a__
			$myprod =~ s/(.+):(\d+)$/$1/; ## Anzahl nach dem : 
            if ($myprod) {
                $testitemvalid = 1;
                my $count = $2;
                my $masterprod = $myprod;
                $PCCOUNT{$masterprod} = $count || 1;
                push(@pcid,$myprod);
            }
		}

#		plog "---xxx1 @pcid $testitemvalid\n";
		
# Listenelemente zur Artikelnummer hinzufügen
		my $i = 0;
		foreach my $art (@pcid) {
	        my ($l1,$l2);
			while (($mykey,$myvalue) = each %FORM) {
				if (($mykey =~ /^l1/) or ($mykey =~ /^l2/)) { 
#					plog "1: $art $mykey,$myvalue\n";
					my ($pat) = split(":",$art);
					if ($mykey =~ /^l1__$pat/) {
						$l1 = ":$myvalue";
#						plog "1 $pcid[$i] $mykey,$myvalue\n";
					}
					if ($mykey =~ /^l2__$pat/) {
						$l2 = ":$myvalue";
#						plog "2 $pcid[$i] $mykey,$myvalue\n";
					}
				}
			}
			# da sich die Artikelnummer ändert, auch Anzahl und Preis mit neuer Nummer speichern
			my ($oldcount,$oldprice,$oldpcid);
			if ((length($l1)) ||(length($l2)) ) {
				$oldcount = $PCCOUNT{$pcid[$i]};
				$oldprice = $PCCUSTPRICE{$pcid[$i]};
				$oldpcid = $pcid[$i];
				undef $PCCOUNT{$pcid[$i]};
				undef $PCCUSTPRICE{$pcid[$i]};
			}
			if (length($l1)) {$pcid[$i] = $pcid[$i] . $l1;}
			if (length($l2)) {$pcid[$i] = $pcid[$i] . $l2;}
			if ((length($l1)) ||(length($l2)) ) {
				$PCCOUNT{$pcid[$i]} =$oldcount;
				$PCCUSTPRICE{$pcid[$i]} = $oldprice;
				foreach my $n (@extorderposname) { ## benutzdef. Felder ebenfalls umspeichern
						${"custom_$n"}{$pcid[$i]} = ${"custom_$n"}{$oldpcid};
						undef ${"custom_$n"}{$oldpcid};
				}

			}
			++$i;
		}
		
		# Falls Variante, Varianten-Artikelnummer für Anzahl eintragen.
		# nur für Sonderfall Listbox oder Radiobutton, nur ein Artikel
		while (($mykey,$myvalue) = each %FORM) {
			if ($mykey =~ /^v__/) {
				if ((length($myvalue))  && ($mykey =~s/^v__//)) { ##nur bei positiver Anzahl
#	plog ("pcid[0]" . $pcid[0] . " count:" . $PCCOUNT{$pcid[0]} . "\n");
					my $i = 0;
					# Hauptartikel steht an erster Position
					my ($art,$a1,$a2) = split(":",$pcid[0]);
					my $cnt = $PCCOUNT{$pcid[0]};  ## Anzahl übernehmen
					$pcid[0] = $myvalue;
					if (length($a1)) {
						$pcid[0] .= ":$a1";
						if (length($a2)) {$pcid[0] .= ":$a2";}
					}
					$PCCOUNT{$pcid[0]} = $cnt;
#	plog ("pcid[0]" . $pcid[0] . " count:" . $PCCOUNT{$pcid[0]} . "\n");

				}
			}
		}

	} 

#	plog "---xxx @pcid $testitemvalid\n";
#	while (my ($xkey,$xvalue) = each %PCCOUNT) {
#		plog "--+xxx $xkey $xvalue\n";
#	}

# Artikelformat im Warenkorb
# ord0!_!Artikelnummer!_!Anzahl(!_!Custompreis!_!Custom1!_!Custom2!_!....)
# Alle Felder nach Anzahl sind optional
# Die Artikelnummer kann noch zwei Listenwerte haben :a1:a2 (mit Doppelpunkt getrennt)
#
	my %PCSTOCK = {}; ## lagermenge für multiplacecart
	
	if ($testitemvalid && (!$silentcommerce || $is_ajax)) { ## ist Artikel vorhanden ?
    ## bei Silentcommerce nicht testen, aber wenn ajax dann schon !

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

        ## Artikelnummern werden geprüft und nur in der DB existierende Artikel in den WK gelegt.
        my @pcid_test = @pcid;
        @pcid = ();
        
	    foreach my $myprod (@pcid_test) {
#			plog "--1 $myprod , $count $PIDS_DESC{$myprod}\n";
			my $col_lbs = $collbs;
			my $scol_lbs = $scollbs;
			
			# Gutscheine
			if ($myprod =~ /^$KZGS/) {$col_lbs = "STAFP2"; $scol_lbs== "STAFP2";}
			my $testprod = is_item_valid($myprod,$col_lbs,$scol_lbs,\$PCSTOCK{$myprod});
#			plog "---xxx2 $testprod $myprod : Stock $PCSTOCK{$myprod} mwk: $PCCOUNT{$myprod} \n";

			if ($#pcid_test == 0) { #nur ein Artikel, evtl. sofort Fehlermeldung
				if (!length($testprod) || ( ($myprod =~ /^$KZGS/) && length($PCSTOCK{$myprod}) && ($PCSTOCK{$myprod} <= 0) )) {# nicht gefunden oder GS kein Bestand 
					if (length($FORM{'directItem'})) { ## inline Fehlermeldung
						$ERR_MESSAGE{'directItem'} = $FORM{'directItem_required'};
					}

					# nächste Seite aufrufen
					undef ($cart_prod_count); ## wk soll neu gelesen werden

					test_for_redirect_placecart(); ## evtl mit Folgekommando weitermachen

					myshowcart(6);   
					return;   
				} else {
                    push(@pcid, $myprod);
                }
 			} else {
                if (!length($testprod) || ( ($myprod =~ /^$KZGS/) && length($PCSTOCK{$myprod}) && ($PCSTOCK{$myprod} <= 0) )) {# nicht gefunden oder GS kein Bestand 
                } else {
                    push(@pcid, $myprod);
                }
            }
		}
	}
    
    #	plog " sort_new_cart_items @pcid\n";

	# multiplacecart mit SID sortieren (für Konfigurator)
	if ($#pcid >0 ) {@pcid = sort_new_cart_items($pgid,@pcid);}
    
    
    my $bCanPlacecartNonCombineableVoucher = 1;
    my @placecartItems = ();
    my $sthGetItem = 0;
    
    if (("!DBVEND!" eq "ACCESS") || ("!DBVEND!" eq "ACCE97")) {
        $sthGetItem = $main::dbh->prepare_cached("SELECT TOP 1 ITEMID, PGID, STAFM2 FROM $t_item WHERE ITEMID = ? AND XISLINK <> 1");
    } else {
        $sthGetItem = $main::dbh->prepare_cached("SELECT ITEMID, PGID, STAFM2 FROM $t_item WHERE ITEMID = ? AND XISLINK <> 1 LIMIT 1");
    }
    
    ## Daten der aktuellen Artikel einlesen.
    ## Das ermöglicht es zum Beispiel herauszufinden, ob Gutscheine in den WK gelegt werden dürfen.
    {
        my $i = 0;
        foreach my $myprod (@pcid) {
            my $itemid = $myprod;
            $itemid =~ s/:.*//;
            my $pTmp = 0;
            $sthGetItem->execute($itemid);
            while (my $pRS = $sthGetItem->fetchrow_hashref()) {
                $pTmp = $pRS;
            }
            push(@placecartItems, $pTmp);
        }
        $i++;
    }
    
    ## Bestimmen, ob schon ein Nicht-Wertgutschein im WK liegt. Dann darf kein 2. hereingelegt werden.
    foreach $line (@pclines) {
        last if (!$bCanPlacecartNonCombineableVoucher);
        
 		my @token = split( /$FD/, $line);
		if ($token[0] eq "ord0") {
            if ($token[1] =~ /^($KZGS[^:]+)/) {
                my $itemid = $1;
                $sthGetItem->execute($itemid);
                while (my $pRS = $sthGetItem->fetchrow_hashref()) {
                    if ($pRS->{STAFM2} !~ /\d*:\d*:1/) { ## Es ist ein normaler Gutschein
                        $bCanPlacecartNonCombineableVoucher = 0;
                    }
                }
            }
        }
    }
    
    ## Artikel im WK suchen und bei gefundenen Anzahl ändern    
	my @found_incart;
 	foreach $line (@pclines) {
 		my @token = split( /$FD/, $line);
		if ($token[0] eq "ord0") {
		  my $i = 0; ## Ist Artikel schon IM WK
		  my $found;
		  foreach $myprod (@pcid) {
		  
             my $masterprod = $myprod;
			 if (($token[1] =~ "^$KZGS") && ($masterprod =~ "^$KZGS")){ ##Wenn ein Gutschein in den Warenkorb gelegt wird
                ## Es darf immer nur ein Gutschein reingelegt werden.
                ## Ausnahmen: 
                ## - Aktueller Artikel ist ein Wertgutschein
                ## - Es befinden sich keine Gutscheine im Warenkorb oder ausschliesslich Wertgutscheine
                
                my $bIsCombineable = 0;
                
                if ($placecartItems[$i]) {
                    if ($placecartItems[$i]->{STAFM2} =~ /\d*:\d*:1/) {
                        ## Aktueller Artikel ist ein Wertgutschein
                        $bIsCombineable = 1;
                    }
                }
                
                if ($bIsCombineable) {
                    ## OK, aktueller Gutschein ist ein Warengutschein.
                    ## Die duerfen immer reingelegt werden.
                } else {
                    ## Prüfen, ob Nicht-Wertgutschein in den Warenkorb gelegt werden darf
                    
                    if ($bCanPlacecartNonCombineableVoucher) {
                        ## Artikel ist der erste normale Gutschein, darf also reingelegt werden.
                        
                    } else {
                        $myprod = $token[1]; ##Aktueller Artikel gleich dem schon im Warenkob befindlichen setzen und so verhindern das ein 2. Gutschein in den Warenkorb gelegt wird
                    }
                }
             }
##			 $masterprod =~ s/(:.*)$//; ## Listenelmente entfernen  
 	
			 if (($token[1] eq $myprod) && ($PCCUSTPRICE{$masterprod} == $token[3])) {
			    my $c = 4; my $customequal = 1;
			    ## Falls sich Werte Positionsfeldern unterscheiden
			    ## ist es ein andere Position im WK
				foreach my $n (@extorderposname) {
					if ($token[$c] ne ${"custom_$n"}{$masterprod}) {
						$customequal=0; last;
					}
					++$c;
				}					
				if ($customequal) { ## gleiche Position gefunden
						# Gutscheine nur einmal in den WK
					if ($myprod =~ "^$KZGS") {$token[2] = 1;} 
					else { ## Nur erlaubt wenn Anzahl != der Anzahl im Wk (Reloadsperre)
 						if ( ($token[2] != $PCCOUNT{$masterprod}) || (!ENABLERELOAD!) ) {
 							if ($PCSTOCK{$masterprod} =~ /[-|\d]+/) { ## leerer Lagerbestand wird nicht ausgewertet
 									if(($token[2] + $PCCOUNT{$masterprod}) > $PCSTOCK{$masterprod}) {
										$PCCOUNT{$masterprod} = $PCSTOCK{$masterprod} - $token[2];
 	 									$ERR_MESSAGE{'LBSAUTO'} = lang::get("TEXT250");
 									}
 							}
	 						$token[2] += $PCCOUNT{$masterprod};
 						}
					}
					
					$found_incart[$i] = 1; $found = 1;
					last;
				}
			 }
 	         ++$i;
		  } ## Artikel gefunden
		  if ($found > 0) {
				# Preis darf sich sich nicht ändern
                my $oldcartline = $pclines[$k];
                
				$pclines[$k] = "ord0$FD$token[1]$FD$token[2]$FD$token[3]";
				my $j = 0;
				foreach my $n (@extorderposname) {
#						my $x = "custom_$n";
#						my $y = ${"custom_$n"}[$i];
#						plog "--in-$n-$j-$x-$y $masterprod\n";
						$pclines[$k] .= $FD . (quotl(${"custom_$n"}{$masterprod}) || $token[$j+4]);
#						plog "--$pclines[$k] quotl(${\"custom_$n\"}{$masterprod}) $token[$j+4]\n";					
					++$j;
			    }					
			    $pclines[$k] .= "$FD\n";
                
                if (defined &Callback::on_placecart) {
                    $pclines[$k] = &Callback::on_placecart($pclines[$k]);
                }
                if (!$pclines[$k]) {
                    $pclines[$k] = $oldcartline;
                }
		   }
		}
		++$k;
 	}	
	
	# Neue Artikel in den WK eintragen
    my $i = 0;
    foreach my $myprod (@pcid) {	
		my $masterprod = $myprod;
		if (!$found_incart[$i]) { ## noch nicht im WK
 		    # Gutscheine nur einmal in den WK
			if ($myprod =~ /^$KZGS/) {$PCCOUNT{$masterprod} = 1;} 
 			if ($PCSTOCK{$myprod} =~ /[-|\d]+/) { ## LBSAUTO
 				if( $PCCOUNT{$myprod} > $PCSTOCK{$myprod}) {
 					$PCCOUNT{$myprod} = $PCSTOCK{$myprod};
 				}
 			}
			my $j=0;
			my $customstr;
			foreach my $n (@extorderposname) {
#				my $k = ${"custom_$n"}[$i];
#				my $y = "custom_$n";
#				plog "-notin--$j-$n-$y-$k\n";
				$customstr .= $FD . quotl(${"custom_$n"}{$masterprod});
				++$j;
			}
			$customstr .= $FD; ## abschließen
			if ($PCCOUNT{$masterprod} > 0) { ## nur wenn Anzahl Artikel > 0					
                my $cartline = "ord0$FD$myprod$FD$PCCOUNT{$masterprod}$FD$PCCUSTPRICE{$masterprod}$customstr\n";
                if (defined &Callback::on_placecart) {
                    $cartline = &Callback::on_placecart($cartline);
                }
                push(@pclines,$cartline) if ($cartline);
			}
		}
		++$i;
	}

	## update cart
    openCart(">", $cart) 
			||  &ack_sys_err("68 $cart doesn't exist and I can`t create it $!\n"); 
            foreach $line (@pclines) {
			   print CART "$line";
			}
	closeCart();

	if ($silentcommerce == 1) {return;} ## keine Ausgabe

	# nächste Seite aufrufen
	undef ($cart_prod_count); ## wk soll neu gelesen werden
	
	test_for_redirect_placecart(); ## evtl. mit Folgekommando weitermachen

	# bei Direkteingabe, Warenkorb immer anzeigen
	if ((!KEINWARENKORB!) && (!defined($FORM{'directItem'}))) {
							## Artikeloffset bei Fortsetzungsseiten
		$prod = $poffs;   ## Ansonsten wird die nachfolgende Produktseite nicht korrekt angezeigt
		if (!(!ZWK_LETZTE_SEITE!)) {# zur Artikelseite zurückkehren
			# sonderbehandlung für Suchergebnis
			if ($pgid =~ /search/) {
				$pgid =~ s/^search//;
	#				 plog "PLACECART: $pgid\n";
				search();
			} else {
				show($pgid);
			}
		} else { 
				if ($pgid == 5) { ## Favoriten
					show(5);
					return;
				}
	# zur Detailseite Seite zurückkehren
	#				plog "PLACECART2: $pgid\n";
	# Falls beim POST mit placecart als dritter Parameter eine Artikelnummer übergeben
	# wird, wird die Detailseite dieses Artikels angezeigt (wichtig für
	# Crossartikel auf Detailseite).
				if (!$myprod) {
					$myprod = pop(@pcid);  ## Artikelnummer holen
				}
				my $hprod;
				if (length($hprod = get_vitem_item($myprod))) {
					$myprod = $hprod;  ## Variante
				}
				showd(0,0,0,$myprod);  ## Detailseite aufrufen
		}
	}
	else {	myshowcart(6); } 
}

# neues Cmd nach placecart ausführen
sub test_for_redirect_placecart {
	if (length($FORM{redirect_arg1})) {
		$args[0] = qform($FORM{redirect_arg1});
		$main::prod = qform($FORM{redirect_arg3});
		goto parse_commands;
	}
}



###############################################################################
# Split Post Data
# name=value
# name_required=errortext
# Werte werden im Hash %FORM{name} = value abgelegt
# Dateiname zusätzlich in %FORM_FILENAME{name} = value
sub split_post_data {
	my $plain = $_[0]; # einfache Frormulardaten erzwingen (für _nwp)
	my $i;
	my $k;

	## zb: multipart/form-data; boundary=---------------------------2931495037448
	my ($type, $boundarystr) = split("; ", $ENV{'CONTENT_TYPE'});
	## Wenn Typ  multipart/form-data neue Auswertungsmethode anwenden
	if ($type eq "multipart/form-data" && !$plain) { ## z.bsp Dateiupload
		my ($dummy, $boundary) = split("=", $boundarystr);
		## Erstes Element entfernen... Ist der erste Trenner, (leeres Element im Array)
        
        my $useCRLF = 1;
        my $strNL = "\r\n";
        
        if ($input !~ /--$boundary\r\n/) {
            $useCRLF = 0;
            $strNL = "\n";
        }
        
		my ($dummy,@blocks) = split("--$boundary$strNL", $input);
		my $remove = "--$boundary--$strNL"; ## müsste letztes Element sein
		for (my $i = 0; $i <= $#blocks; $i++) {
			$blocks[$i] =~ s/$remove//g;
		    chop($blocks[$i]) if ($useCRLF); ## \r entfernen
            chop($blocks[$i]); ## \n entfernen
		 	my ($header, $content) = split("$strNL$strNL", $blocks[$i], 2); ## Erster Block ist der Header
		 																## und der komplette Rest Content
			($header, my $dummy) = split("$strNL", $header);
			##plog "D,$header\n";
			if ($header =~ /name="(\w+)"/) {
				my $strfilename = "";
				my $name = $1;
                if ($header =~ /filename=".*\\([^\\"]+)"/) { ##evtl. Pfad entfernen (IE)
				##	plog("HEADER__IE: $1\n");
					$strfilename = $1;			## IE
				} elsif ($header =~ /filename="([^"]+)"/) {
				##	plog("HEADER_MOZ: $1\n");
					$strfilename = $1;			## Mozilla
				}
# nur Bilddateien füer Upload erlauben					
				if ($strfilename =~ /(\.gif|\.jpg|\.jpeg|\.png|\.zip|\.rar|\.pdf|\.doc|\.txt|\.xls|\.csv)$/i) { 
#					print "D,$1\n";
					$FORM{$name} = $strfilename;
					$FORM_FILEDATA{$name} = $content;
				} else {
					if ($strfilename) { ## Dateiupload
						$FORM{$name} = "Dateityp nicht erlaubt!";
					} else {			## Sonstige POST-Daten
						$FORM{$name} = $content;
                        if ($name =~ /(\w+)_required$/i) {
                            push(@required,$name);
                        }
					} 
					$FORM_FILEDATA{$name} = "Dateityp oder Dateiname ungültig!";
				}
			}
 		}
	} else { ## normales Formular
		# split the name value pairs on '&'
#		my $stack;
#		while (my ($pack,$file,$line,$sub,$hasargs) = caller(++$i)) {
#			$stack .= "$i $pack - $line - $sub - $hasargs | ";
#		} 
#		plog "split_post0: $stack\n";
#		plog "split_post1: $input\n";
		my @pairs =  split( /&/, $input);
		#determine the variables and their values
		##	get_cart() für  $my_ctype kann hier nicht durchgeführt werden,
		##  weil userid noch nicht gelesen ist 
		#plog "D,+++++++++++++++++++++++++ UserType: $my_ctype\n";
		foreach $pair (@pairs) {
			($name, $value) = split(/=/, $pair,2);
			$RAWF{qrawf($name)} = qrawf($value); ## wg. XSS
			$value =~ tr/+/ /; ## '+' nach ' ' 
			$_ = $name;      ##save description of required values
##			plog "D,TYPE:$my_ctype\n";
##			plog "FORM: $name -- $value\n";
			if (/_required$/i) {
				push(@required,$name);
			} else {
				push(@required,"-");
			}
			if (($my_ctype < 2) && ($args[0] ne "gwsql")) { ##normaler Benutzer 
					$name  = &retrans($name);    ## wg. : für Listen
					$name  =~tr/\"\'´`\(\)}{//d; ## make secure
					$value = &retrans($value);   ## nach ANSI für Mailausgabe
					$value =~tr/´`}{//d; ## make secure
					$value = deqform($value);
			} else { ##admin oder gwsql
				$value =~ s/%([a-fA-F0-9][a-fA-F0-9])/pack("C",hex($1))/eg;
			}
#			plog "FORM: $name -- $value\n";

			## kommt ein Feld mehrfach vor und enthält es "_LIST",
			## dann mit !_! an Liste anhängen
			if ((defined $FORM{$name}) && ($name =~ "_LIST")) {
			$FORM{$name} .= "$FD$value";
			} else {
				$FORM{$name} = $value;
			}
		}
	}
	# check if all required values are present
	foreach my $i (@required) {
		my $k = $i; 
		$k =~s/_required$//;
		if ($k ne "-") {
			if (!length($FORM{$k})) {
				$ERR_MESSAGE{$k} = $FORM{$i};
			}
		}
	} 
}


# http urlencoded -> html
sub trans {
  local($x) = $_[0]; local($out,$i,$l);
  $x=~s/%0D%0A/<br>/g;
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

###############################################################################
# Ende einer Messageseite mit BACK-Button
#
sub tail {
	print "<p><form><input type=\"button\" value=\"". lang::get("TEXT040") . "\" onClick=\"history.back()\"$tagend>";
	print "</form></p>\n<hr>$logotxt</body></html>";
}

###############################################################################
# Ende einer Messageseite mit CLOSE-Button
#
sub tailx {
	print "<p><center><form><input type=\"button\" value=\"" . lang::get("TEXT041"). "\" onClick=\"self.close()\"$tagend>";
	print "</form></center></p><hr>$logotxt\n</body></html>";
}

#################################################################################
# Write message 
# Identifier __text__
sub message {
#	plog "message: $_[0] $_[1] $_[2] $_[3]\n"; 
	my $text    = $_[0];     # Ersetzungstext für Message
	my $title	= $_[1];     # Titel
	my $msgtype = $_[2];     # template oder 0 = Fehlermeldung 1 = Ok Meldung 5 keine Favoriten
	my $close   = $_[3];     # mit close button bei 1 und nicht babrechen
							 # sonst abbrechen
	$text  =~ s/[\x0-\x1f]//g; ## CR,LF TBAS entfernen 

	# noch nicht eingelesen ?
	if (!($#ppagenr >=0)) {
		my $subcatid  = get_subcat();
		read_pages($subcatid); ## Seiten für __catalog__ lesen
		buildPageArray();
	}

	my $okmessage;
	my $templ;
#	if (length($msgtype) > 3) {
#		$templ =  $msgtype; ## es ist ein Template angegeben
#		$msgtype = -1;
#	}
#	elsif ($msgtype == 0 ) {	$templ = $pimage[$PGIDS_PAGEINDEX{8}];}   ## Fehlermeldung
	if ($msgtype == 0 ) {		$templ = $pimage[$PGIDS_PAGEINDEX{8}];}   ## Fehlermeldung
	elsif ($msgtype == 1 ) {	$okmessage=1; $templ = $template[$PGIDS_PAGEINDEX{8}];} ## Ok Meldung
	elsif  ($msgtype == 5 ) {	$templ = $pimage[$PGIDS_PAGEINDEX{5}];}   ## keine Favoriten

	$g_msgtype = $msgtype + 1; ## für Webcontrol
	
	plog "M,$templ,$title,$text\n";     # Logfile Analyse
			
	if (length($templ) > 1) {
		pheader();
		local @lines;
        
        if (defined &Callback::override_template) {
            my $newfilename = &Callback::override_template($templ);
            if ($newfilename) {
                $templ = $newfilename;
            }
        }
        
		read_templ($catalog_home .  "/"  . $templ,100);
		my $tabcnt = 0;
		foreach $ln (@lines) {
			$_ = $ln;
	  	    if (/<HEAD>/i) { $_ = wkheader($_, $catalog_home .  "/"  . $templ);}
		    if (defined &ShopControl::printateob) {
		  	   if (/\/body>/io) {$_ = shop_control($_);}
 			}
			if (/__text__/) {$_ =~ s/__text__/$text/; }
			if (/__titel__/) {$_ =~ s/__titel__/$title/; }
			my $x;
			if ($close) { $x = "self.close()"; } else 
			{ $x = "history.back()"; }
 		    if ((/__catalog__/) &&  ($called_by_cgi)) {
				$ebenerc_text="";
				ebene0_ebenerec(); # ebene 0 anzeigen	
				$_ =~ s/__catalog__/$ebenerc_text/;
		    }
		    if ((/$ph_tab/o) && ($called_by_cgi)) {
				if ((!$tabcnt) || ($tabcnt <= $#page_tabs)) {
					my $tmp = printtab($tabcnt);
					$_ =~ s/$ph_tab/$tmp/;
					++$tabcnt;
				} else {$_ =~ s/$ph_tab//;}
		    }

			if (/__back__/) {$_ =~ s/__back__/$x/;}
			domacro(0,-1);
		    $_ = standardids($_);
			print $_;
		}
	} else { ## kein Template 
		&head($title,1);
		print "<H4>$text</H4>";
		if ($close==1) {tailx();} else {tail();}
	}
	## für Logfile
	#  plog ("R,$args[0],$key,$args[2],$host,$acttime,$browser,$h_id,$my_kundennr,$g_wkprodsum,$g_adsource\n");
	if (!$okmessage) { $args[0] = "usermsg-$args[0]"; }
	$text =~ s/,/ /g;
	$text =~ s/<[^>]*>//g; ##HTML entf.
	$args[2] = $text;
	## Bei Fehermeldung, die nicht aus dem Bestellvorgang kommen hier abbrechen
	if ($close != 1) { goto endofcommand; }
}

#################################################################################
# Write Header
# 
sub head {
	my $title = $_[0];
	pheader($_[1]);
	print "<html> \n <head> \n <title> $title </title> \n </head>\n"; 
	print "<body text=\"#000080\" bgcolor=\"#FFFFEB\" vlink=\"#800080\" alink=\"#0000FF\">\n";
}


###############################################################################
# Write System Error
#
sub ack_sys_err {
	$text= $_[0];
	&head("System Error",1);
	my $stack;
	my $i = 0;
	while (my ($pack,$file,$line,$sub,$hasargs) = caller(++$i)) {
		$stack .= "$i $pack - $line - $sub - $hasargs<br>\n";
	} 
	my $altertext = $text;
    
    # In Liveview das fehlerhafte Statement anzeigen
    if (!$main::liveview) {
        if ($text =~ /SQL/i) {
            $altertext = "a internal error occurred,<br>please see the shop logfile for details!";
        }
    }
	
    print "<h2>This Error has occured: <br>$altertext <br><br></h2>\n$stack";
	my ($sec,$min,$hour,$mday,$mon,$year) = localtime($acttime); 
	$mon += 1; $year += 1900;

	my $datestr = sprintf("%02d.%02d.%4d %02d:%02d.%02d",$mday,$mon,$year,$hour,$min,$sec);
	plog "M,SysError($datestr) : $text\n";
	
	&tail(); 
    
    # Kann zb benutzt werden um eigene Logs zu erstellen oder Mails zu versenden
    if (defined &Callback::on_syserr) {
        Callback::on_syserr($text);
    }
    
    exit(1);
}

###############################################################################
# no_products
# Kein Artikel im Warenkorb
sub no_products {
	if (!INLINEMESSAGES! == 0) { ## Meldungsseite
	    message(lang::get("TEXT031"),lang::get("TEXT032"),0,1);
	} else {
	    ## kein Artikel im WK
		$ERR_MESSAGE{'TEXT031'} = lang::get("TEXT031");
	 	myshowcart(6);
	 }   
}
###############################################################################
# Bestellsumme zu gering für Gutschein
sub voucher_minimum_not_reached {
	if (!INLINEMESSAGES! == 0) { ## Meldungsseite
	    message(lang::get("TEXT035"),lang::get("TEXT036"),0,1);
	} else {
	    ## zu geringe Bstellsuumme
		$ERR_MESSAGE{'TEXT035'} = lang::get("TEXT035");
	 	myshowcart(6);
	 }   
}

###############################################################################
# no_zahlart
# Keine Zahlungsart ausgewählt
sub no_zahlart {
	if (!INLINEMESSAGES! == 0) { ## Meldungsseite
	    message(lang::get("TEXT033"),lang::get("TEXT034"),0,1);
	} else {
	    ## inline Fehlermeldung für Zahlart
		$ERR_MESSAGE{'TEXT033'} = lang::get("TEXT033");
	 	myshowcart(6);   
	}
}



##########################################
# erezugt automatische Elemente des Headers
sub wkheader {
	 my $x = $_[0];
	 my $tmplpath = $_[1];
	 
 	# letztes Element der Pfadliste (Dateiname) entfernen
	$tmplpath =~ /^(.*)\//;  $tmplpath = $1;
 	## für Asym ist $catalog_home ne $base_path
	$tmplpath =~s/^$catalog_home//;        ##etl. asym Verz entfernen
	$tmplpath = $base_path . $tmplpath . "/";
	 
     $secure |= is_ssl();
     
     my $s;
	 ## muss direkt hinter head stehen
	 if ($x =~ /<HEAD>/i && $called_by_cgi) {

		if (($secure != 1) || ($liveview)) {
			$s = "<head>\n<base href=\"$script_home/$tmplpath\"$tagend>\n";
			
		} else { 
			$s = "<head>\n<base href=\"$sec_script_home/$tmplpath\"$tagend>\n";
			$catalog_abs = $sec_catalog_abs; 
		}
		$s .= "<!-- ShopPilot $IBOShop_version -->\n";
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
	my $text202 = lang::get("TEXT202");
	my $text200 = lang::get("TEXT200");
	print "<script type=\"text/javascript\" language=\"JavaScript\"> \n function chgwk(xarticle,pack,min,oldvalue) { \n";
	print "var wknr;";
	my $t = qq |
	wknr = eval('document.Anz' + xarticle).elements[0].value;
	if ((pack > 1) && (wknr%pack != 0)) {alert ('$text200'); eval('document.Anz' + xarticle).elements[0].value = oldvalue; return false;}
	if ((min > 1) && (wknr < min) && (wknr != 0)) {alert ('$text202'); eval('document.Anz' + xarticle).elements[0].value = oldvalue; return false;}
	return true;
	|;
	print $t;
	print "\n}\n";
	print "</script>\n";
}

sub CheckEmail {
	if (!($_[0] =~ /^\s*[A-Z0-9._\-+]+@[A-Z0-9\-.]+\s*$/i)) {
		return 0;
	} 
	return 1;
}

# nur Kundendefinierte Zahlarten erlauben
sub isZahlungsartEnabled {
	my $c = $_[0];
	foreach my $i (split(',', $my_ivalue{'ZAHLUNGSART'})) {
#		plog "D, $c $i\n";
		if ($i == $c) {	return 1; }
	}
	return 0;
}

# Zahlungsart aufgrund von Artikeln im WK ausschließen
sub isZahlungsartDisabled {
	my $c = $_[0];
	my $ex = $_[1]; ## Kommagetrennte Liste der auszuschließenden Zahlungsarten
	foreach my $i (split(',',$ex)) {
		if ($i == $c) {	return 1; }
	}
	if ($c >= 2000) {return 1;} # diese Zahlart nie anzeigen (Paypal Express)
	return 0;
}


sub getdefaultZahlungsart {
	my $z =$_[0];
	my @i = split(',',$z);
	return $i[0];
}




## Die auskommentierten Variablen / Zeilen können zum Debuggen benutzt werden
#my $CARTCNT = 0;
#my $CARTOPENED = 0;
#my $CARTCLOSED = 0;
use Fcntl qw(:flock);
sub openCart {
    my ($mode, $filename) = @_;
    
    #main::plog("D, CART $filename ($mode) - OPEN (opened carts: $CARTCNT ($CARTOPENED, $CARTCLOSED))\n");
    my $cartlock = int(!CARTLOCK!);
    
    if ($^O =~ /win/i) {
        if ($cartlock) {
            my $retry = 10; # max 10x 1 sec warten, dann abbruch!
            while (-e($filename . ".lck")) {
                main::plog("D, CART $filename ($mode): could not get lock, retrys left: $retry\n");
                if (!$retry) {
                    main::plog("D, CART $filename ($mode): could not get lock, EXIT!\n");
                    die "internal error!";
                }
                $retry--;
                sleep(1);
            }
            if (!open(CART, $mode, $filename)) {
                #main::plog("D, CART $filename ($mode): could not open file, err: $!\n");
                return 0;
            } 
            open(CARTLOCKFILE, ">", $filename . ".lck") or die $!;
            close(CARTLOCKFILE);
        } else {
            if (!open(CART, $mode, $filename)) {
                #main::plog("D, CART $filename ($mode): could not open file, err: $!\n");
                return 0;
            } 
        }
    } else {
        if (!open(CART, $mode, $filename)) {
            #main::plog("D, CART $filename ($mode): could not open file, err: $!\n");
            return 0;
        } 
        if ($cartlock) {
            my $retry = 10; # max 10x 1 sec warten, dann abbruch!
            while (!flock(CART, LOCK_EX | LOCK_NB)) {
            #while (!flock(CART, LOCK_EX | LOCK_NB)) {
                main::plog("D, CART $filename ($mode): could not get lock, retrys left: $retry\n");
                if (!$retry) {
                    main::plog("D, CART $filename ($mode): could not get lock, EXIT!\n");
                    die "internal error!";
                }
                $retry--;
                sleep(1);
            }
        }
    }
    #$CARTCNT++;
    #$CARTOPENED++;
    return 1;
}

sub closeCart {
    #$CARTCNT--;
    #$CARTCLOSED++;
    #main::plog("D, CART $filename ($mode) - CLOSE (opened carts: $CARTCNT ($CARTOPENED, $CARTCLOSED))\n");
    if ($^O =~ /win/i) {
        unlink("$temp_cart_dir/$key.lck");
    } else {
        flock(CART, LOCK_UN); ## Unlock
    }
    close(CART);
}


# index bestimmen
sub get_zahlungsart_index {
	for(my $i=0; $i <= $#zahlungssystemid; ++$i) {
		if ($zahlungssystemid[$i] == $gzahlungsart_selected) {
			return $i;
		}			 
	}
}

#Anzeigetext, Versandk,[klasse-zuschlag:klasse-zuschlag:...],Zahlungskosten,Versandkostenfrei,Steuer, Alt.Bezeichnung
#$LZ{"0"} = ["DEUTSCHLAND",0-200:400-700,0.0,1,Inland,DE];
#$LZ{"2"} = ["EU",0-800:400-1700,0.0,0,UStID,EU];
#$LZ{"4"} = ["SCHWEIZ",0-800:400-1700,0.0,0,steuerfrei,CH];
#@lzorder = (0,2,4);
#$PZ{"1"} = [0,2,4]; # Nachnahme
#$PZ{"2"} = [0,4]; # Kreditkarte

!LIEFERZONEN!

#*   v ZahlungsID  0       1             2            3                  4          5   
#$ZS{"1"} = ['businness', 'description','ReturnPage','CancelReturnPage','Currency'] # Paypal
#$ZS{"3"} = ['businness', 'description','ReturnPage','CancelReturnPage','Currency'] # Paypal

!ZAHLUNGSSYTEME!

return 1;