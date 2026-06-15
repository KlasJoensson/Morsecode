# Morse code

## Description

This was developed using the board nRF52840-DK from Nordic semiconductor.

It will make led 0 on the board blink the morse code for the letter on the keyboard. E.g. if 'A' is prest it will make one short and then one long blink.
It has the signals for A-Z and 0-9 implemented, as well as the standard punctuation marks and some of the procedure sign.
Since the at-sign ('@') is used as both separator in e-mails and as a sign for end of transmission, I've chosen to use the underscore sign ('_') as end of transmission.
The information about the codes to used is from Wikipedia (https://sv.wikipedia.org/wiki/Morsealfabetet).

### Implemented procedure signs

Below is a table of the implemented procedure signs.

 Sign | Description |
|-----|-------------|
|  =  | Section separator |
|  +  | End sign |
|  _  | End of transmission (instead of @, since it's used in e-mails) |
|  #  | Distinguishing mark |
|  §  | Understood or verified sign |
|  ~  | Listening sign |