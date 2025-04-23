#!/usr/bin/perl

our $HTML2PS_PATH = 'html2ps';
our $PS2PDF_PATH = 'ps2pdf14';

  
my $orientation;
my $filename_in = "temp" . $ARGV[0] . ".html";
my $filename_cfg = "html2pdfcfg.ipl";

open(INFILE,"< $filename_in");
my @data = <INFILE>;
close INFILE;

my $cmd = qq[$HTML2PS_PATH $orientation --rcfile $filename_cfg
  2>/dev/null | $PS2PDF_PATH -sPAPERSIZE=legal
  -dAutoFilterColorImages=false -dColorImageFilter=/FlateEncode -
  ];

$cmd =~ s/\s+/ /gs; # Umbrüche aufräumen

print "Content-type: application/pdf\n\n";
 
# Befehl ausführen, den STDIN mit dem HTML-Dokument "füttern"
open(CMD, '|-', $cmd) or die($!);
print CMD join("\n",@data);
close(CMD);

# inputdatei löschen
unlink $filename_in;

