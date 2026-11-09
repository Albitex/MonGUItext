#include "inpoutdll.h"
#include "fungen.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <time.h>


// definitions of CHAR TYPE:
//
// the 'char types' are the characters used in the code of transmission data
// from GUI to analysis engine.
//
// char type= f>fen, d>depth, e>depthLOW, m>multipv, n>multipvLOW, a>delta, b>deltaLOW,
//            g>n.LOWmoves, h>hash, t>threads, l>n.limit moves(mod.limited analysis), i>limited analysis,
//            c>create log 
//

namespace inpoutFun
{
	using namespace std;

	extern string Fen, Depth, Depthl, Multipv, Multipvl, Delta, Deltal;
	extern string Movesl, Hash, Thread, Limitm, Anal, Crlog, mvalue, mvalue1, mvalue2;
	extern string bestm, perc, ntotg, nwint, ndrawt, nloset;
	extern string bestm1, perc1, ntotg1, nwint1, ndrawt1, nloset1;
	extern string bestm2, perc2, ntotg2, nwint2, ndrawt2, nloset2;
	extern string timet, htime, mtime, stime, mstime, ntgames;
	extern int pwint, pdrawt, ploset, pwint1, pdrawt1, ploset1, pwint2, pdrawt2, ploset2;

	int nmp = 0; // n. possible moves, equivalent to nms of engine.
	// movrat= type container, nmGt= Move number(of a possible move,ex.:1.d4 nmGt='1').
	string movrat = " ", nmGt = " ";

	// Possible moves vector declaration nmsG[]
	const int dim = 70;
	string nmsG[dim];

	// Buffer in memoria (RAM) al posto dei vecchi file inpout.txt e move.txt
	string bufferInvioMotore = "";
	string ultimaRigaStats = "";
	string bufferMosseRicevute = "";
	string nMoveRicevuto = "";
	bool motoreFermato = false;
	bool stopRichiestoDaGui = false;


	// Function: transform char decimal in int decimal. 
	int tdcid(char dec) {
		int decm = 0;
		switch (dec)
		{
		case '0':decm = 0;break;
		case '1':decm = 1;break;
		case '2':decm = 2;break;
		case '3':decm = 3;break;
		case '4':decm = 4;break;
		case '5':decm = 5;break;
		case '6':decm = 6;break;
		case '7':decm = 7;break;
		case '8':decm = 8;break;
		case '9':decm = 9;break;
		default:decm = 0;break;
		}

		return decm;
	}


	// Function: transform number string in int.
	int Sinterod(string nintero)
	{
		int esp = 1, lun = 0, i = 0, out = 0, outx;char carati;
		// string length in input
		lun = nintero.length();
		int cont = lun - 1;
		// read character from right
		do {
			basic_string <char>::reference refnintero = nintero[cont];
			carati = refnintero;
			//if character is not valid
			if (lnd(carati) == 0)
				return out;
			// if character is valid
			else {
				outx = tdcid(carati);
				// if n.character=1
				if (lun == 1) {
					return out = outx;
				}
				// if n.character>1
				else {
					if (cont == lun - 1) {
						out = outx;
					}
					else {
						esp *= 10;out += outx * esp;
					}
				}
			}
			cont--;
		} while (cont >= 0);

		return out;
	}


	// Function: eliminates the comma (delete ',').
	string elimv(string ndoublv)
	{
		int lung = 0, i = 0;string out = " "; char caratv;
		// string length in input
		lung = ndoublv.length();
		for (i = 0;i < lung;i++) {
			basic_string <char>::reference refndoublv = ndoublv[i];
			caratv = refndoublv;
			if (caratv != '.') {
				out += caratv;
			}
			else {
				break;
			}
		}

		return out;
	}


	// Trasform a number string in percentage(%) int.
	int percwdl(string numsg, string numst)
	{
		int ngame, ngamet, per;

		if (numsg == " " || numsg == "0" || numst == "0") {
			return per = 0;
		}
		ngame = Sinterod(numsg);
		ngamet = Sinterod(numst);
		per = (int)(ngame * 100) / ngamet;
		return per;
	}


	// Function for linpout(), used to verify if the bestmove is a normal move
	// or of capture, then add or no two string.
	int numolet(string inmovl)
	{
		char car; int a = 0;// if a=0 does not add the string (the 2° string is a number)
		basic_string <char>::reference refinmovl = inmovl[0];
		car = refinmovl;
		switch (car) {
		case 'a':
		case 'b':
		case 'c':
		case 'd':
		case 'e':
		case 'f':
		case 'g':
		case 'h':a = 1;break;
		default:a = 0;break;
		}

		return a;
	}


	// Nuove funzioni ponte per Standard Input / Output (cin / cout)
	string inotext::prelevaComandoInvio()
	{
		string cmd = bufferInvioMotore;
		bufferInvioMotore = "";
		return cmd;
	}

	bool inotext::isStopRichiesto()
	{
		return stopRichiestoDaGui;
	}

	void inotext::resetStopRichiesto()
	{
		stopRichiestoDaGui = false;
	}

	void inotext::riceviRigaMotore(string riga)
	{
		if (riga.empty()) return;

		if (riga == "p") {
			motoreFermato = true;
		}
		else if (riga.rfind("g ", 0) == 0) {
			ultimaRigaStats = riga;
		}
		else if (riga.rfind("NMOVE ", 0) == 0) {
			nMoveRicevuto = riga.substr(6);
		}
		else {
			bufferMosseRicevute += riga + "\n";
		}
	}


	// Function: prepare string data in memory for engine stdin,
	// preceded by "z" character.
	int inotext::writetext(char m)
	{
		string tempm;

		// write the acquired FEN
		if (m == 'z') {
			tempm = "zf" + Fen + " ";
			bufferInvioMotore += tempm;
		}
		else {
			tempm = "f " + Fen + " ";
			bufferInvioMotore += tempm;
		}
		// WRITE PARAMETERS
		if (Depth != "7") {
			tempm = "zd" + Depth + " ";
			bufferInvioMotore += tempm;
		}
		if (Depthl != "7") {
			tempm = "ze" + Depthl + " ";
			bufferInvioMotore += tempm;
		}
		if (Multipv != "3") {
			tempm = "zm" + Multipv + " ";
			bufferInvioMotore += tempm;
		}
		if (Multipvl != "3") {
			tempm = "zn" + Multipvl + " ";
			bufferInvioMotore += tempm;
		}
		if (Delta != "100") {
			tempm = "za" + Delta + " ";
			bufferInvioMotore += tempm;
		}
		if (Deltal != "150") {
			tempm = "zb" + Deltal + " ";
			bufferInvioMotore += tempm;
		}
		if (Movesl != "7") {
			tempm = "zg" + Movesl + " ";
			bufferInvioMotore += tempm;
		}
		if (Hash != "256") {
			tempm = "zh" + Hash + " ";
			bufferInvioMotore += tempm;
		}
		if (Thread != "2") {
			tempm = "zt" + Thread + " ";
			bufferInvioMotore += tempm;
		}
		if (Limitm != "17") {
			tempm = "zl" + Limitm + " ";
			bufferInvioMotore += tempm;
		}
		if (Crlog != "0") {
			tempm = "zc" + Crlog + " ";
			bufferInvioMotore += tempm;
		}
		if (Anal != "0") {
			tempm = "zi" + Anal + " ";
			bufferInvioMotore += tempm;
		}
		if (autost == 1) {
			tempm = "zu" + gamest + " ";
			bufferInvioMotore += tempm;
		}
		if (saveG == 1) {
			tempm = "zs1 ";
			bufferInvioMotore += tempm;
		}

		return 1;
	}


	// Function: prepare moves data string in memory for engine stdin,
	// preceded by "m" character.
	int inotext::writeMtext()
	{
		int i; string movout;

		// write "read moves" state for analysis engine
		bufferInvioMotore += "S ";
		// write moves if select all moves 
		if (loadm == 0) {
			for (i = 0;i < nmp;i++) {
				movout = nmsG[i] + "m ";
				bufferInvioMotore += movout;
			}
		}
		// write moves if select only some single moves
		else {
			for (i = 0;i < nmE;i++) {
				movout = nmsout[i] + "m ";
				bufferInvioMotore += movout;
			}
		}

		return 1;
	}


	// Function: set stop flag in memory for GUI to send "a" to engine stdin.
	void writestop()
	{
		stopRichiestoDaGui = true;
	}


	// Function: READ TEXT FROM MEMORY BUFFER (instead of inpout.txt).
	int readtb()
	{
		int e = 0;
		string bestma = " ", bestmb = " ", bestmc = " ", bestmd = " ";

		if (ultimaRigaStats.empty()) {
			return 1;
		}

		istringstream input(ultimaRigaStats);

		// read type text identification symbol
		input >> movrat;
		if (movrat != "g") {
			return 1;
		}
		else {
			// read n.total games
			input >> ntgames;
			// read hours, minutes, seconds, milliseconds
			input >> htime;
			input >> mtime;
			input >> stime;
			input >> mstime;
		}
		// read first move, BEST MOVE
		input >> movrat;
		if (movrat != "a") {
			return 1;
		}
		else {
			input >> bestmc;
			input >> bestmd;
			// move the White 
			if (bestmd != "..") {
				bestma = bestmd;
				input >> bestmb;
				e = numolet(bestmb);
				if (e == 1) {
					bestm = bestmc + " " + bestma + " " + bestmb;
					input >> perc;
				}
				else {
					bestm = bestmc + " " + bestma;
					perc = bestmb;
				}
			}
			// move the Black
			else {
				input >> bestma;
				input >> bestmb;
				e = numolet(bestmb);
				if (e == 1) {
					bestm = bestmc + " " + bestmd + bestma + " " + bestmb;
					input >> perc;
				}
				else {
					bestm = bestmc + " " + bestmd + bestma;
					perc = bestmb;
				}
			}
			input >> ntotg;input >> nwint;
			if (Anal == "0" || Anal == "f") {
				input >> ndrawt;input >> nloset;
			}
			else {
				input >> mvalue;
				input >> movrat;
				mvalue = elimv(mvalue);
				perc = elimv(perc);
			}
		}
		// 2° move
		input >> movrat;
		if (movrat != "b") {
			return 0;
		}
		else {
			input >> bestmc;
			input >> bestmd;
			if (bestmd != "..") {
				bestma = bestmd;
				input >> bestmb;
				e = numolet(bestmb);
				if (e == 1) {
					bestm1 = bestmc + " " + bestma + " " + bestmb;
					input >> perc1;
				}
				else {
					bestm1 = bestmc + " " + bestma;
					perc1 = bestmb;
				}
			}
			else {
				input >> bestma;
				input >> bestmb;
				e = numolet(bestmb);
				if (e == 1) {
					bestm1 = bestmc + " " + bestmd + bestma + " " + bestmb;
					input >> perc1;
				}
				else {
					bestm1 = bestmc + " " + bestmd + bestma;
					perc1 = bestmb;
				}
			}
			input >> ntotg1;input >> nwint1;
			if (Anal == "0" || Anal == "f") {
				input >> ndrawt1;input >> nloset1;
			}
			else {
				input >> mvalue1;
				input >> movrat;
				mvalue1 = elimv(mvalue1);
				perc1 = elimv(perc1);
			}
		}
		// 3° move
		input >> movrat;
		if (movrat != "c") {
			return 0;
		}
		else {
			input >> bestmc;
			input >> bestmd;
			if (bestmd != "..") {
				bestma = bestmd;
				input >> bestmb;
				e = numolet(bestmb);
				if (e == 1) {
					bestm2 = bestmc + " " + bestma + " " + bestmb;
					input >> perc2;
				}
				else {
					bestm2 = bestmc + " " + bestma;
					perc2 = bestmb;
				}
			}
			else {
				input >> bestma;
				input >> bestmb;
				e = numolet(bestmb);
				if (e == 1) {
					bestm2 = bestmc + " " + bestmd + bestma + " " + bestmb;
					input >> perc2;
				}
				else {
					bestm2 = bestmc + " " + bestmd + bestma;
					perc2 = bestmb;
				}
			}
			input >> ntotg2;input >> nwint2;
			if (Anal == "0" || Anal == "f") {
				input >> ndrawt2;input >> nloset2;
			}
			else {
				input >> mvalue2;
				input >> movrat;
				mvalue2 = elimv(mvalue2);
				perc2 = elimv(perc2);
			}
		}

		return 0;
	}


	// Function: to display the percentage (%) in progressbar.
	int logper(int pper)
	{
		int outp, copy;
		if (pper > 0 && pper < 25) {
			return outp = 2;
		}
		else if (pper > 24) {
			copy = pper - (50 - pper);
			if (copy > 100)
				return outp = 100;
			else if (copy >= 0 && copy < 5)
				return outp = 4;
			else if (copy > 4 && copy <= 100)
				return copy;
		}
		else
			return 0;
	}


	// Function: trasform the nwin,ndraw,nlose string in percentage (%) string.
	void trperc()
	{
		if (Anal == "0" || Anal == "f") {
			pwint = percwdl(nwint, ntotg);
			pdrawt = percwdl(ndrawt, ntotg);
			ploset = percwdl(nloset, ntotg);
			pwint1 = percwdl(nwint1, ntotg1);
			pdrawt1 = percwdl(ndrawt1, ntotg1);
			ploset1 = percwdl(nloset1, ntotg1);
			pwint2 = percwdl(nwint2, ntotg2);
			pdrawt2 = percwdl(ndrawt2, ntotg2);
			ploset2 = percwdl(nloset2, ntotg2);
		}
		else {
			pwint = logper(Sinterod(perc));
			pdrawt = 0;
			ploset = 0;
			pwint1 = logper(Sinterod(perc1));
			pdrawt1 = 0;
			ploset1 = 0;
			pwint2 = logper(Sinterod(perc2));
			pdrawt2 = 0;
			ploset2 = 0;
		}

		char cartm = '0';
		if (!mstime.empty()) {
			cartm = mstime[0];
		}
		timet = htime + " h " + mtime + "' " + stime + "," + cartm + "''";
	}


	// Function: export in GUI of readtb() function.
	int inotext::linpout() {
		int outltx;
		outltx = readtb();
		if (outltx == 0)
			trperc();
		return outltx;
	}


	// Delete-reset memory buffers (and keep log.txt reset intact!).
	void inotext::resettxt(char t)
	{
		if (t == 'a') {
			ultimaRigaStats = "";
			bufferInvioMotore = "";
		}
		else if (t == 'b') {
			bufferMosseRicevute = "";
			nMoveRicevuto = "";
			motoreFermato = false;
			stopRichiestoDaGui = false;
		}
		else {
			// Mantiene intatto il reset del file log.txt
			ofstream cfile("log.txt");
			cfile << ""; cfile.close();
		}
	}


	// Reset and init variables.
	void inotext::resetvar()
	{
		perc = " ";ntotg = " ";nwint = " ";ndrawt = " ";nloset = " ", mvalue = " ";
		perc1 = " ";ntotg1 = " ";nwint1 = " ";ndrawt1 = " ";nloset1 = " ", mvalue1 = " ";
		perc2 = " ";ntotg2 = " ";nwint2 = " ";ndrawt2 = " ";nloset2 = " ", mvalue2 = " ";
		bestm = " ";bestm1 = " ";bestm2 = " ";
		pwint = 0;pdrawt = 0;ploset = 0;pwint1 = 0;pdrawt1 = 0;ploset1 = 0;pwint2 = 0;pdrawt2 = 0;ploset2 = 0;
	}


	// Read moves from memory buffer (instead of move.txt).
	int inotext::readnmsG()
	{
		char kar; int state = 0, states = 0, stnow = 0;
		string movens = " ";

		if (bufferMosseRicevute.empty()) {
			return 0;
		}

		// 1. Controlliamo prima se il motore ha inviato stallo ("t") o FEN errata ("i")
		if (bufferMosseRicevute.find("\nt\n") != string::npos || bufferMosseRicevute.rfind("t\n", 0) == 0)
			return -1;
		if (bufferMosseRicevute.find("\ni\n") != string::npos || bufferMosseRicevute.rfind("i\n", 0) == 0)
			return -2;

		// 2. Saltiamo il banner iniziale di Stockfish posizionandoci esattamente su "MOVES_START"
		size_t posStart = bufferMosseRicevute.find("MOVES_START");
		if (posStart == string::npos) {
			return 0; // Il blocco mosse non è ancora arrivato o è vuoto
		}

		// Leggiamo SOLO a partire da MOVES_START in poi!
		istringstream readmv(bufferMosseRicevute.substr(posStart));

		int j = 0;
		while (readmv >> movens)
		{
			if (movens == "MOVES_END") break;
			if (movens == "MOVES_START") continue;

			stnow = 0;
			if (movens.length() >= 2) {
				kar = movens[0];
				if (kar == 'n' && movens[1] == '.') {
					state++; stnow = 1; j = 0; states = 1;
				}
			}

			if (state > 0 && stnow == 0) {
				if (j == 1 && movens != "..") {
					if (states == 1) {
						nmsG[state - 1] = movens + " "; states = 0;
					}
					else {
						nmsG[state - 1] += movens + " ";
					}
				}
				if (movens != " ")
					j = 1;
			}
		}

		// Read n. move received from engine
		if (!nMoveRicevuto.empty()) {
			nmGt += nMoveRicevuto + " ";
		}

		if (state == 0)
			state = -1;
		nmp = state;

		return state;
	}



	// Read the stop flag in memory deriving from engine (instead of move.txt).
	int readstope()
	{
		return motoreFermato ? 1 : 0;
	}

	string inotext::getTestoMosseFormattato()
	{
		size_t s = bufferMosseRicevute.find("MOVES_START");
		size_t e = bufferMosseRicevute.find("MOVES_END");
		if (s == string::npos || e == string::npos || e <= s) return "";
		// Salta "MOVES_START\n" (12 caratteri)
		return "\n  " + bufferMosseRicevute.substr(s + 12, e - (s + 12));
	}
}
