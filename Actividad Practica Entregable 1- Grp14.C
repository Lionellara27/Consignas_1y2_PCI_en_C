Algoritmo APE_1
	Definir Edad, CervezaPref, TamanoMuestra, EdadPromedioApa, PromedioApa, ContadorApa, contApa, contIpa, contPorter, contNinguna como Entero
	Definir Precio, PrecioMin, PrecioMax, PrecioPromedio, contPromedio, Aux como Real
	
	// Inicialización de variables
	Aux <- 0
	EdadPromedioApa <- 0
	ContadorApa <- 0
	TamanoMuestra <- 0
	PromedioApa <- 0
	contApa <- 0
	contIpa <- 0
	contPorter <- 0
	contNinguna <- 0
	PrecioPromedio <- 0
	PrecioMax <- 0
	PrecioMin <- 0
	contPromedio <- 0
	
	// Valor para ingresar al bucle
	Edad <- 0
	Precio <- 1
	
	Mientras (Edad < 45 Y Precio > 0) hacer
		Mostrar "Ingrese su Edad: "
		Leer Edad
		Mostrar "Cervezas populares: \n1:Ipa\n2:Apa\n3:Porter\n4:Ninguna\n"
		Mostrar "Seleccione la cerveza de su preferencia: "
		Leer CervezaPref
		Mostrar "Ingrese cuanto deberia costar una pinta: "
		Leer Precio
		Si (Edad <= 0) O (Precio < 100) O (CervezaPref <> 1) O (CervezaPref <> 2) O (CervezaPref <> 3) O (CervezaPref <> 4) entonces
			Mostrar "Fin de la muestra"
		Fin Si
		TamanoMuestra <- TamanoMuestra + 1 //si llego aca, el tamaño de la muesta aumenta en 1
		Si (CervezaPref == 2) entonces
			EdadPromedioApa <- EdadPromedioApa + Edad
			ContadorApa <- ContadorApa + 1
		Fin Si
		Si (Edad >= 18 Y Edad <= 25) entonces
			Si (CervezaPref == 1) entonces
				contIpa <- contIpa + 1
			Sino
				Si (CervezaPref == 2) entonces
				contApa <- contApa + 1
			Sino
				Si (CervezaPref == 3) entonces
				contPorter <- contPorter + 1
			Sino
				Si (CervezaPref == 4) entonces
				contNinguna <- contNinguna + 1
			Fin Si
		Fin Si
		Mientras (Precio <> 0) hacer
			PrecioPromedio <- PrecioPromedio + Precio
			contPromedio <- contPromedio + 1
			Si (Precio > PrecioMax) entonces
				Aux <- Precio
				PrecioMax <- Aux
			Sino
				Si (Precio < PrecioMax Y Precio < PrecioMin) entonces
				Aux <- Precio
				PrecioMin <- Aux
			Sino
				Si (PrecioMin > PrecioMax) entonces
				Aux <- PrecioMin
				PrecioMin <- PrecioMax
				PrecioMax <- Aux
			Fin Si
		Fin Mientras
	Fin Mientras
	
	// Cálculo del promedio de edad de las personas con preferencia por la APA
	PromedioApa <- EdadPromedioApa / ContadorApa
	
	// Cálculo del promedio de Precio
	PrecioPromedio <- PrecioPromedio / contPromedio
	
	// Mostrar en pantalla
	Mostrar ("Resultado de la encuesta")	
	Mostrar ("El tamaño de la muestra fue de ", TamanoMuestra)
	Mostrar ("Edad promedio preferencia que prefieren la cerveza APA es de ", PromedioApa, " años")
	
	//mostrar cerveza preferida 
	Si (contIpa > contApa Y contIpa > contPorter Y contIpa > contNinguna) entonces
		Mostrar "La cerveza IPA es la preferida de los jovenes"
	Sino
		Si (contApa > contIpa Y contApa > contPorter Y contApa > contNinguna) entonces
		Mostrar "La cerveza APA es la preferida de los jovenes"
	Sino
		Si (contPorter > contIpa Y contPorter > contApa Y contPorter > contNinguna) entonces
		Mostrar "La cerveza PORTER es la preferida de los jovenes"
	Sino
		Si (contNinguna > contIpa Y contNinguna > contApa Y contNinguna > contPorter) entonces
		Mostrar "Ninguna cerveza es preferida"
	Sino
		Mostrar ("Hay un empate entre al menos dos tipos de cerveza")
Fin Si

	Mostrar ("El precio promedio de la pinta debería ser de $", PrecioPromedio, " el precio máximo: $", PrecioMax, " y el mínimo $", PrecioMin)
FinAlgoritmo
