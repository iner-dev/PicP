/**
 *	nom:		main.c
 *	auteurs:	Baptiste Legrix
 *	date:		23 oct 2026
 *	version	0.1

 *	descriptif:  sert de generateur PWM controlable en frequance,periode et proportion
 * 	cablage:     nappe PORTD vers LCD, b3 vers RS, b2 vers RW et B0 vers E, C2 vers ocilo, A0 vers potar 0, B1 vers Interupteur0, C0:1 vers col1:2 , C3:C7 vers col3:Row3, E2 vers Col4
 * 	tests:           test1: les periodes 10,256,2272 (V)
 *                   test2: les frequance 100000,3906,440 (V)
 *                   test3: la proportion d'alumage (V)
 *	validation: totale


/****************************************************************************/
/*		I N C L U D E S   S T A N D A R D S        							*/
/****************************************************************************/
#include <xc.h>
#include "PicP.h"


/****************************************************************************/
/*		C O N F I G U R A T I O N	                                        */
/****************************************************************************/
#pragma config OSC = XT         // Oscillator Selection bits (XT oscillator)
#pragma config WDT = OFF        // Watchdog Timer Enable bit (WDT disabled #pragma config OSC = ECIO


/****************************************************************************/
/*		C O N S T A N T E S  S Y M B O L I Q U E S		                   */
/****************************************************************************/




/****************************************************************************/
/*		P R O T O T Y P E S   D E   F O N C T I O N S						*/
/****************************************************************************/
void init(void);

/****************************************************************************/
/*		V A R I A B L E S    G L O B A L E S			                    */
/****************************************************************************/

t_VirtualPort LCDControle;
t_VirtualPort KeypadVP;
long periode = 1000;
octet taping_mode=0;
octet freq_mode=0;
t_key_bitmap scan;
octet scan_int;

/****************************************************************************/
/*		T R A I T E M E N T S   D' I N T E R R U P T I O N                  */
/****************************************************************************/

void  __interrupt(high_priority) myHighint(void)             // High priority interrupt
{
    if(TMR0IF){
        resetTMR0();// r� initialise le TMR0
        if(!taping_mode)confPWM1(freq_mode ? 1000000l/periode : periode,analogRead(AN0));
    }
    if(INT1IF){
        INT1IF=0;
        INTEDG1 = 1- PORTBbits.RB1;
        freq_mode = PORTBbits.RB1;
        if(freq_mode){
            printLCD("\rfrequance Hz = \n        \n");
        }else{
            printLCD("\rperiode us =   \n        \n");
        }
        periode = 1000000l/periode;
        printIntLCD(periode);
    }
}



/****************************************************************************/
/*		F O N C T I O N     P R I N C I P A L E 							*/
/****************************************************************************/
void main(void) {
    
    init();
    
    
while(1) 
{
    scan = keyPadRead();
    scan = scan & keyBitmapChange(scan);
    scan_int = keyBitmapToIntPL(scan);
    if(taping_mode){
        if(scan_int<10 && (periode*10 + scan_int)<(freq_mode?500000:4000)){
            periode = periode*10 + scan_int;
            gotoLCD(1,0);
            printIntLCD(periode);
        }else if(scan_int == 15){
            if(periode<(freq_mode?249:2)){
                printLCD("\nHors limite");
                while(!isKeySet(keyPadRead(),KEY_D));
                printLCD("\n0          ");
                periode=0;
            }else{
                taping_mode=0;
            }
        }else if(scan_int == 14){
            periode = periode/10;
            gotoLCD(1,0);
            printIntLCD(periode);
            printLCD(" ");
        }
    }
    if(isKeySet(scan,KEY_D)){
        taping_mode=1;
        periode=0;
        stopCCP1();
        printLCD("\n0                ");
    }
}
    return;
}
	
  /* Fin de la fonction main() */


/****************************************************************************/
/*		Z O N E   D E   S O U S   P R O G R A M M E S 							*/
/****************************************************************************/

	/*Mettre ici les sous programmes*/




/* Fin de la zone de sous programmes */
void init()
{	
    beginVPort(&LCDControle);
    addBitsVPort(&LCDControle,PB,3,-2);
    addBitsVPort(&LCDControle,PB,0,1);
    confLCD(&VPD,&LCDControle);
    confCurseurLCD(enable,disable,disable);
    confTMR0ms(200,enable); // configure le TMR0 en ms
    
    TRISAbits.RA0 = 1;
    confAnalog(enable,PCFG_A0); // config analog input
    
    TRISCbits.RC2 = 0;
    
    beginVPort(&KeypadVP);
    addBitsVPort(&KeypadVP,PC,0,2);
    addBitsVPort(&KeypadVP,PC,3,5);
    addBitsVPort(&KeypadVP,PE,2,1);
    confKeyPadVP(&KeypadVP);
    printLCD("\rperiode en us = \n1000");
    TRISBbits.RB1 = 1;
    confINT(disable,PORTBbits.RB1+1,disable);
    
    freq_mode = PORTBbits.RB1;
    if(freq_mode){
        printLCD("\rfrequance Hz = \n1000");
        periode = 1000;
    }else{
        printLCD("\rperiode us =   \n1000");
        periode = 1000;
    }
}