

Krajevi recenica:

	2 entera
	
	.!?
	
	!'  .'  ?'
	
	." !" ?" 
	

	....      <---- Znaci nije 3 tacke ,  vec 4 tacke kraj recenice
	
	
	: 
		ako :
			if (c == ':' && (isupper(nextChar) || nextChar == '\"')) {
				// Može se tretirati kao kraj rečenice
			}
	
	samo sto nije samo ASCII
	
	
	tako da cu da radim sledece :
	
	
	
	
	
	
	2 entera je "SIGURNO KRAJ"
	
	
	. ! ?   u "pasusu" ako nije  u donjem nizu 
	
		
    const char* fakeSentenceEndings[] = {
            "Mr.", "Mrs.", "Dr.", "Ms.", "Jr.", "Sr.",
            "e.g.", "i.e.", "etc.", "vs.", "U.S.", "U.K.",
            NULL   // To know where is end of this array
        };