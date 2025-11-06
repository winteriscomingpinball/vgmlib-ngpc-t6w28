#coded by winteriscoming
#simplified by Chris Ahchay
# Headers now retained in all cases as this is used by v2 of the music driver
import sys
import os

print ("started ngpc vgm to C script...")

filename=os.path.basename(sys.argv[1])

print ("input file name is: " + filename)

outfile_c = filename[0:len(filename)-4]+".c"
c_name = filename[0:len(filename)-4]+""

infile = open(filename,'r+b')

readdata=b''

newdata=bytearray()

for b in infile:
    readdata=readdata+b

infile.close()

i=0
outfile = open(outfile_c,'w')

outfile.write("//This is a NGPC VGM file converted to c format\n");
outfile.write("// Input file: " + filename + "\n");
outfile.write("// Output file: " + outfile_c + "\n");
outfile.write("const unsigned char " + c_name + "[] = {\n")
i=0
for b in readdata:
    outfile.write('0x{0:0{1}X}'.format(b,2) + ",")
    i+=1
    if (i>=16):
       i=0
       outfile.write("\n")
    
    
outfile.write("};")
outfile.close()
