package lang;

our %mytexts;
our %m_shipping_zones_names_overrides;
do "./mytexts.pm"; # Sprachtexte einlesen

# Sprache als 2 Buchstabencode ermitteln
our ($fullname_dummy,$m_lang);

sub init { 
    ($fullname_dummy,$m_lang) = split(/,/,@main::SCATLANGNAME[$main::gsubcat_selected-1]);
    if (!$fullname_dummy && !$m_lang) {
        $m_lang = 'de'; #default ist de falls kein Subkatalog gewählt
    }
    $m_init_done = 1;
#    main::plog("++++++++++++++ $fullname_dummy $m_lang $main::gsubcat_selected\n");
}

our $m_JSSynced = 0;
our $m_init_done = 0;

sub init_langjs {
	if ($main::liveview) {
		my ($dev,$ino,$mode,$nlink,$uid,$gid,$rdev,$size,$atime,$mtime,$ctime,$blksize,$blocks) = stat("mytexts.pm");
		my $lastsync = 0;
		if (open(F, "<", "language.stat")) {
			while (<F>) {
				if ($_ =~ /synced=(\d+)/) {
					$lastsync = $1;
					last;
				}
			}
			close(F);
		}
    
		if ($lastsync < $mtime) {
       

			foreach my $lang (keys(%{$mytexts{TEXT000}})) {
				open(F, ">", $main::catalog_home . "/language-$lang.js") or die $!;
				print F "window.TEXTS = {";

				foreach my $key (keys(%mytexts)) {
					my $text = $mytexts{$key}->{$lang};
					if (!($text =~ m/["|\n]/)) { # keine Texte mit " oder \n
						print F qq|"$key":"$text",|; #JSON
					}
				}
				print F qq|"$lang":"$lang"};|; #JSON

	   			my @taxes = ($main::g_val_add_tax[0],$main::g_val_add_tax[1],$main::g_val_add_tax[2]);
				foreach my $tax (@taxes) {
					$tax =~ s/,/./;
					$tax = "0" if (!$tax);
				}
				print F qq| window.CONST = { taxes: ["$taxes[0]","$taxes[1]","$taxes[2]"] };|;
				close(F);
            
			}
        
			open(F, ">", "language.stat") or die $!;
			print F "synced=$mtime\n";
			close(F);
		}
		$m_JSSynced = $mtime;
	}
}

sub islang {
    return $_[0] eq $m_lang;
}

sub print {
    my $id = shift;
    main::syserr("id is required") if (!$id);
    my $t = get($id);
#	ssp::trace(" LANGUAGE:$m_lang,$t");
	main::mprint($t);
	
    return $ssp::noinc;
}

sub get {
    my $id = shift;
    my $pVars = shift;
    my $pTargetLang = shift;

    if (!$m_init_done) { #beim ersten Aufruf initialisieren
        init();
    }

    main::syserr("id is required") if (!$id);

    if (!$m_JSSynced) { #beim ersten Aufruf JS-Files generieren, wird in init_langjs gesetzt
        init_langjs();
    }

    if (defined($mytexts{$id})) {
        my $lang = lc($pTargetLang) || $m_lang;
        my $out = $mytexts{$id}->{$lang};
		if (!length($out)) {
			$out = $mytexts{$id}->{'de'}; # Deutscher Text ist default
		}; 
		# Variablen ersetzen
        if ($pVars) {
            foreach my $key (keys(%$pVars)) {
                $out =~ s/\$$key/$pVars->{$key}/;
            }
        }
        return $out;
    } else {
        return qq|<span style="background-color:red; color:white; font-weight:bold; ">*** text ($id) not found ***</span>|;
    }
}

our @country_names;
sub get_country_names {
	# falls Liste noch leer
	if ($#country_names < 0) {
		# für alle Zonen 
		foreach my $id (@main::lzorder) {
			my $pZone = $main::LZ{$id};
			my $countrycode = $pZone->[6];
			my $countryname = $pZone->[0];
			if ($m_shipping_zones_names_overrides{$countrycode}) {
				$countryname = $m_shipping_zones_names_overrides{lc($countrycode)}->{$m_lang} || $countryname;
			}
#			ssp::trace("get_country_name:$countryname  $m_lang");
			#hash bilden
	        $tmpZones{$id} = {
				value => $countrycode,
				label => uc($countrycode) . " - " . $countryname,
	 		};
			push(@country_names,$tmpZones{$id});
		}			
	}
	return \@country_names; 
}


sub getlang {
	return $m_lang;
}

sub printlang {
	main::mprint(getlang());
	return $ssp::noinc;
}

sub css {
	my $path = $_[0];
	$path =~ s/\-de/\-$m_lang/; # "-de" das Sprachkrzel darf nur einmal vorkommen
	main::mprint $path;
}


sub get_content_of_file {
    my $filename = shift;
    my $format = shift;
    my $type = shift;
    
    my $out = "";
    my $lang = $m_lang;
    
    if ($filename =~ /^[0-9a-zA-Z_]+$/) {
        $filename =~ s/_([a-zA-Z0-9]+)$/.$1/;
        my $file = $ssp::catalog_home . "/files_" . $lang . "/" . $filename;
        open(TMP, "<", $file) or die $! . ": $file"; 
        if ($format eq 'js') {
            $out = join("", <TMP>);
            $out =~ s/\r?\n/ /g;            
            $out =~ s/'/\\'/g;  
        } else {
            if ($type eq 'embedded') {
                $main::FORM{TMP_LANGUAGE_NO_CONVERSION} = 1;
                $out = ssp::get_embedded('show', "files_" . $lang . "/" . $filename, 0);
                $main::FORM{TMP_LANGUAGE_NO_CONVERSION} = 0;
            } else {
                $out = join("\n", <TMP>);
            }
        }
        close(TMP);
    }
    return $out;
}

sub print_content_of_file {
    my $filename = shift;
    my $out = get_content_of_file($filename, 'default');
    main::mprint($out);
    return $ssp::noinc;
}

sub print_content_of_file_embedded {
    my $filename = shift;
    my $out = get_content_of_file($filename, 'default', 'embedded');
    main::mprint($out);
    return $ssp::noinc;
}

sub print_content_of_file_js {
    my $filename = shift;
    main::mprint(get_content_of_file($filename, 'js'));
    return $ssp::noinc;
}

# mehrsprachiger Systemtext abrufen z.B. TEXT101
sub systemtext {
	my $line = shift;
	$line =~ s/(TEXT\d\d\d)/&get($1)/e; 
	return $line;
}

return 1;






