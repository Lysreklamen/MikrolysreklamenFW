/*
 * pgmplayer.c
 *
 * Created: 14.09.2019 19:05:32
 *  Author: medlem
 */ 

#include "Mikrolysreklamen.h"
#include "pgmplayer.h"
#include "ff/ff.h"
#include "ff/diskio.h"
#include <avr/io.h>
#include <util/delay.h>

#ifdef UKA15
uint16_t bulbMapping[NUM_LEDS][3] = {{200, 300, 400},
{201, 301, 401},
{202, 302, 402},
{203, 303, 403},
{204, 304, 404},
{205, 305, 405},
{206, 306, 406},
{207, 307, 407},
{208, 308, 408},
{210, 310, 410},
{211, 311, 411},
{212, 312, 412},
{213, 313, 413},
{214, 314, 414},
{215, 315, 415},
{216, 316, 416},
{217, 317, 417},
{218, 318, 418},
{219, 319, 419},
{220, 320, 420},
{221, 321, 421},
{222, 322, 422},
{223, 323, 423},
{225, 325, 425},
{226, 326, 426},
{227, 327, 427},
{228, 328, 428},
{229, 329, 429},
{230, 330, 430},
{231, 331, 431},
{232, 332, 432},
{233, 333, 433},
{234, 334, 434},
{235, 335, 435},
{236, 336, 436},
{237, 337, 437},
{238, 338, 438},
{239, 339, 439},
{240, 340, 440},
{241, 341, 441},
{245, 345, 445},
{246, 346, 446},
{247, 347, 447},
{248, 348, 448},
{249, 349, 449},
{250, 350, 450},
{251, 351, 451},
{252, 352, 452},
{253, 353, 453},
{254, 354, 454},
{255, 355, 455},
{256, 356, 456},
{257, 357, 457},
{258, 358, 458},
{259, 359, 459},
{265, 365, 465},
{266, 366, 466},
{267, 367, 467},
{268, 368, 468},
{269, 369, 469},
{270, 370, 470},
{271, 371, 471},
{272, 372, 472},
{273, 373, 473},
{274, 374, 474},
{275, 375, 475},
{276, 376, 476},
{280, 380, 480},
{281, 381, 481},
{282, 382, 482},
{283, 383, 483},
{284, 384, 484},
{285, 385, 485},
{286, 386, 486},
{287, 387, 487},
{288, 388, 488},
{289, 389, 489},
{290, 390, 490},
{291, 391, 491},
{292, 392, 492},
{293, 393, 493},
{294, 394, 494},
{295, 395, 495}
};

#endif // UKA15
#ifdef UKA17
uint16_t bulbMapping[NUM_LEDS][3] = {{200, 300, 400},
{201, 301, 401},
{202, 302, 402},
{203, 303, 403},
{204, 304, 404},
{205, 305, 405},
{206, 306, 406},
{207, 307, 407},
{208, 308, 408},
{209, 309, 409},
{210, 310, 410},
{211, 311, 411},
{215, 315, 415},
{216, 316, 416},
{217, 317, 417},
{218, 318, 418},
{219, 319, 419},
{220, 320, 420},
{221, 321, 421},
{225, 325, 425},
{226, 326, 426},
{230, 330, 430},
{231, 331, 431},
{232, 332, 432},
{233, 333, 433},
{234, 334, 434},
{235, 335, 435},
{236, 336, 436},
{237, 337, 437},
{238, 338, 438},
{239, 339, 439},
{240, 340, 440},
{241, 341, 441},
{242, 342, 442},
{243, 343, 443},
{245, 345, 445},
{246, 346, 446},
{247, 347, 447},
{248, 348, 448},
{249, 349, 449},
{250, 350, 450},
{251, 351, 451},
{252, 352, 452},
{253, 353, 453},
{254, 354, 454},
{255, 355, 455},
{256, 356, 456},
{260, 360, 460},
{261, 361, 461},
{262, 362, 462},
{263, 363, 463},
{264, 364, 464},
{265, 365, 465},
{266, 366, 466},
{267, 367, 467},
{268, 368, 468},
{269, 369, 469},
{270, 370, 470},
{271, 371, 471},
{272, 372, 472},
{273, 373, 473},
{275, 375, 475},
{276, 376, 476},
{277, 377, 477},
{278, 378, 478},
{279, 379, 479},
{280, 380, 480},
{281, 381, 481},
{282, 382, 482},
{283, 383, 483},
{284, 384, 484},
{285, 385, 485},
{286, 386, 486},
{287, 387, 487},
{288, 388, 488},
{289, 389, 489},
{290, 390, 490},
{291, 391, 491},
{292, 392, 492},
{293, 393, 493},
{294, 394, 494},
{295, 395, 495}
};

#endif // UKA17

#ifdef UKA19
uint16_t bulbMapping[NUM_LEDS][3] = {
{200, 300, 400},
{201, 301, 401},
{202, 302, 402},
{203, 303, 403},
{204, 304, 404},
{205, 305, 405},
{206, 306, 406},
{207, 307, 407},
{208, 308, 408},
{209, 309, 409},
{210, 310, 410},
{211, 311, 411},
{212, 312, 412},
{213, 313, 413},
{214, 314, 414},
{220, 320, 420},
{221, 321, 421},
{222, 322, 422},
{223, 323, 423},
{224, 324, 424},
{225, 325, 425},
{226, 326, 426},
{227, 327, 427},
{230, 330, 430},
{231, 331, 431},
{232, 332, 432},
{233, 333, 433},
{234, 334, 434},
{240, 340, 440},
{241, 341, 441},
{242, 342, 442},
{243, 343, 443},
{244, 344, 444},
{245, 345, 445},
{250, 350, 450},
{251, 351, 451},
{252, 352, 452},
{253, 353, 453},
{254, 354, 454},
{260, 360, 460},
{261, 361, 461},
{262, 362, 462},
{263, 363, 463},
{264, 364, 464},
{265, 365, 465},
{266, 366, 466},
{267, 367, 467},
{268, 368, 468},
{269, 369, 469}
};
#endif

#ifdef UKA21
uint16_t bulbMapping[NUM_LEDS][3] = {
{201, 301, 401},
{202, 302, 402},
{203, 303, 403},
{204, 304, 404},
{205, 305, 405},
{206, 306, 406},
{207, 307, 407},
{208, 308, 408},
{209, 309, 409},
{210, 310, 410},
{211, 311, 411},
{212, 312, 412},
{213, 313, 413},
{221, 321, 421},
{222, 322, 422},
{223, 323, 423},
{224, 324, 424},
{225, 325, 425},
{226, 326, 426},
{227, 327, 427},
{231, 331, 431},
{232, 332, 432},
{233, 333, 433},
{234, 334, 434},
{235, 335, 435},
{236, 336, 436},
{237, 337, 437},
{238, 338, 438},
{241, 341, 441},
{242, 342, 442},
{243, 343, 443},
{244, 344, 444},
{245, 345, 445},
{246, 346, 446},
{247, 347, 447},
{248, 348, 448},
{251, 351, 451},
{252, 352, 452},
{253, 353, 453},
{254, 354, 454},
{255, 355, 455},
{256, 356, 456},
{257, 357, 457},
{258, 358, 458},
{259, 359, 459},
{261, 361, 461},
{262, 362, 462},
{263, 363, 463},
{264, 364, 464},
{265, 365, 465},
{266, 366, 466},
{267, 367, 467},
{271, 371, 471},
{272, 372, 472},
{273, 373, 473},
{274, 374, 474},
{275, 375, 475},
{276, 376, 476},
{281, 381, 481},
{282, 382, 482},
{283, 383, 483},
{284, 384, 484},
{285, 385, 485},
{286, 386, 486},
{287, 387, 487},
{288, 388, 488},
{291, 391, 491},
{292, 392, 492},
{293, 393, 493},
{294, 394, 494},
{295, 395, 495},
{296, 396, 496},
{297, 397, 497},
{298, 398, 498},
{1, 51, 101},
{2, 52, 102},
{3, 53, 103},
{4, 54, 104},
{5, 55, 105},
{6, 56, 106},
{7, 57, 107},
{8, 58, 108}
};
#endif

#ifdef UKA23
uint16_t bulbMapping[NUM_LEDS][3] = {
{209, 309, 409},
{208, 308, 408},
{207, 307, 407},
{206, 306, 406},
{205, 305, 405},
{204, 304, 404},
{203, 303, 403},
{202, 302, 402},
{201, 301, 401},
{213, 313, 413},
{212, 312, 412},
{211, 311, 411},
{210, 310, 410},
{221, 321, 421},
{220, 320, 420},
{219, 319, 419},
{218, 318, 418},
{222, 322, 422},
{223, 323, 423},
{224, 324, 424},
{225, 325, 425},
{226, 326, 426},
{227, 327, 427},
{228, 328, 428},
{229, 329, 429},
{230, 330, 430},
{231, 331, 431},
{235, 335, 435},
{236, 336, 436},
{232, 332, 432},
{234, 334, 434},
{233, 333, 433},
{237, 337, 437},
{238, 338, 438},
{239, 339, 439},
{240, 340, 440},
{241, 341, 441},
{242, 342, 442},
{243, 343, 443},
{244, 344, 444},
{245, 345, 445},
{246, 346, 446},
{247, 347, 447},
{248, 348, 448},
{249, 349, 449},
{250, 350, 450},
{251, 351, 451},
{252, 352, 452},
{253, 353, 453},
{254, 354, 454},
{255, 355, 455},
{256, 356, 456},
{260, 360, 460},
{259, 359, 459},
{258, 358, 458},
{257, 357, 457}
};
#endif

#ifdef ARK100
uint16_t bulbMapping[NUM_LEDS][3] = {
{220, 320, 420},
{201, 301, 401},
{202, 302, 402},
{203, 303, 403},
{204, 304, 404},
{205, 305, 405},
{206, 306, 406},
{207, 307, 407},
{208, 308, 408},
{209, 309, 409},
{210, 310, 410},
{211, 311, 411},
{212, 312, 412},
{213, 313, 413},
{214, 314, 414},
{215, 315, 415},
{216, 316, 416},
{217, 317, 417},
{218, 318, 418},
{219, 319, 419},
{221, 321, 421},
{222, 322, 422},
{223, 323, 423},
{224, 324, 424},
{225, 325, 425},
{226, 326, 426},
{227, 327, 427},
{228, 328, 428},
{229, 329, 429},
{230, 330, 430},
{231, 331, 431},
{232, 332, 432},
{233, 333, 433},
{234, 334, 434},
{235, 335, 435},
{236, 336, 436},
{237, 337, 437},
{238, 338, 438},
{239, 339, 439},
{240, 340, 440},
{241, 341, 441},
{242, 342, 442}
};
#endif


uint8_t pgm_player(){
	FIL playlist;
	FIL sequence;
	volatile FRESULT fr;
	uint8_t res = 0;
	_delay_ms(1000);
	fr = f_open(&playlist, "playlist.txt", FA_READ);
	// Set red light if error in opening playlist
	set_error_color(res);
	if (fr) return (int)fr;
	
	while(pgm_read_playlist(&playlist, &sequence) == FR_OK){
		res = pgm_read_preamble(&sequence);
		set_error_color(res);
		if (res) return res;
	
		while( pgm_read_sequence_frame(&sequence) == PGM_LINE_READ_SUCCESSFULLY){
			pushframe(frameBuffer, 1);
		}
	}
	
	
	
	
	return 0;
}


// Reads the playlist, gets the name of the next sequence, translates to file pointer, then sets the read cursor in the playlist to the start of the next sequence.
uint8_t pgm_read_playlist( FIL* playlist, FIL* sequence ){
	UINT br; // Number of bytes read
	volatile FRESULT fr = FR_OK;
	
	// Check if sequence file is actually open, close it if open
	if (sequence){
		f_close(sequence);
	}
	
	uint8_t file_name[64] = {0}; // Does not support a sequence name longer than 64 characters
	
	/* read as much of the playlist file that can fit in the buffer */
	// The read operation continues until a '\n' is stored, reached end of the file or the buffer is filled with len - 1 characters.
	// The read string is terminated with a '\0'.
	f_gets(&file_name, 64, playlist);
	//fr = f_error(playlist);
	//set_error_color(fr);
	if (fr) return (int)fr;
	fr = f_eof(playlist);
	if (fr) return (int)fr;
	
	/* replace newline character with file ending plus string termination so we can use the buffer as a file name */
	/* Be warned there could be either both cr and lf or just one of them */
	uint8_t i = 0;
	while (i < 64){
		if ((file_name[i] == '\n')||(file_name[i] == '\r')){
			file_name[i] = '.';
			file_name[i+1] = 'p';
			file_name[i+2] = 'g';
			file_name[i+3] = 'm';
			file_name[i+4] = '\0';
			break;
		}
		i++;
	}
	
	/* Rewind read/write pointer the number of bytes read minus the lenght of the line read */
	//fr = f_lseek(playlist, f_tell(playlist) - (br-));
	//if (fr) return (int)fr;
	
	fr = f_open(sequence, file_name, FA_READ);
	set_error_color(fr);
	if (fr) return (int)fr;
	
	//f_close(&fil);
	return 0;
}

uint8_t pgm_read_preamble(FIL* file){
	// Skip the preamble of the pgm file
	// TODO read and parse the preamble
	uint8_t lines = 0;
	uint8_t character;
	volatile FRESULT fr;
	UINT br; // Number of bytes read
	
	while (lines<3) {
		fr = f_read(file, &character, 1, &br);
		if (fr) return (int)fr;
		if (character == '\n') {
			lines++;
		}
	}
	return 0;
}

// Read one line (which equals one frame in the sequence) from the pgm file and write it to the frameBuffer.
// When one line is read the read/write pointer is set to point to the start of the next line.
// (it assumes that the end of a line is marked by only the newline character (no cr)
// This function would probably be more efficient if the bulb mapping was given "inverted"
// meaning having a map of which byte (DMX address) in the pgm line that corresponds to which bulb
// instead of having a map of which bulb maps to which byte in the pgm file
// Takes a sequence file FIL as input
uint8_t pgm_read_sequence_frame(FIL* file){
	UINT br; // Number of bytes read
	volatile FRESULT fr;
	uint8_t buffer[512]; // This can probably be reduced, one pgm line is assumed to consist of at least 512*2 bytes if every byte is only one ascii character (one digit value)
	uint8_t pgmFrameBuffer[512]; // 512 addresses in one DMX universe
	uint8_t bytebuffer[3];
	uint8_t character;
	uint8_t dmxaddress = 0;
	uint16_t pgmbyteno = 0; // byte counter per line
	
	volatile uint8_t foo = 0;
	
	uint8_t linefeed = 0;
	uint8_t i = 0;
	uint8_t dmxbyte = 0;
	while (!linefeed) {
		fr = f_read(file, &buffer, 512, &br);
		if (fr == FR_INVALID_OBJECT){
			fr = f_open(file, "Pride.pgm", FA_READ);
		} else if (fr){
			return PGM_FILE_ERROR;
		}
		if (br < 512){
			return 0;
		}
		for (uint16_t j=0; j<512; j++){
			character = buffer[j];
			if (character == '\n') {
				translateIntoFrameBuffer(pgmFrameBuffer);
				linefeed = 1;
				// Rewind read/write pointer the number of bytes read minus the number of bytes processed (j) skip the newline (-1)
				fr = f_lseek(file, f_tell(file) - (br-j-1));
				if (fr) return (int)fr;
				return PGM_LINE_READ_SUCCESSFULLY;
			} else if (character == ' ') { // Then we have read the ascii for one byte (up to 3 ascii characters)
				dmxbyte = 0;
				// convert the up to three ascii characters to one byte
				uint8_t digit = 0;
				for (uint8_t k=0; k<i; k++){
					digit = (bytebuffer[k] * pow(10, (i-k-1)));
					dmxbyte += digit;
				}
				pgmFrameBuffer[pgmbyteno] = dmxbyte; // Fill the pgm line (frame) in a buffer first
				pgmbyteno++;
				
				i = 0;
			} else {
				bytebuffer[i] = character - '0'; // Subtract ascii value for 0 per digit
				i++;
			}
		}
	}
	return -1;
}

// Since we have defined the bulb mapping the way we have, then we have to do an extra translation step once we have buffered one full pgm frame
uint8_t translateIntoFrameBuffer(uint8_t* pgmFrameBuffer){
	for (uint8_t bulbNo=0; bulbNo<NUM_LEDS; bulbNo++){
		for (uint8_t bulbChannelNo=0; bulbChannelNo<BULBCHANNELS; bulbChannelNo++){
			frameBuffer[bulbNo][bulbChannelNo] = pgmFrameBuffer[bulbMapping[bulbNo][bulbChannelNo]-1];
		}
	}
	return 0;
}

/*
// Reads the second line of the pgm file
FRESULT read_line_2(FIL* fp, void* buff){
	volatile FRESULT fr; // File action result
	UINT br; // Number of bytes read
	uint8_t character = 0;
	uint8_t iterator = 0;
	while(character != '\r'){
		fr = f_read(&fp, character, 1, &br);
		buff[iterator] = character;
	}
	fr = f_read(&fp, character, 1, &br);
	if (character == '\n'){
		return 0;
	} else {
		return FR_INT_ERR;
	}
}
*/
