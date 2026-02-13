
%% configuring webcam
webcamlist;         %show all available webcamera connected
cam = webcam(2);    %create variable for camera stored on first row
preview(cam);       %live preview on webcam "cam"

%% Configuring ROI for HCHO TVOC temp humidity and CO2 only
img=snapshot(cam);
imshow(img); roi = round(getPosition(imrect)) % run this code to get the position of roi using mouse

%% Configuring ROI for PM2.5
img=snapshot(cam);
imshow(img);
roi2 = round(getPosition(imrect)) % run this code to get the position of roi using mouse of pm2.5 only



%%%%%%%%%%%%copy and run code from here%%%%%%%%%%

%% configuring serial port for labview
close all;                          %close
s = serial('COM21');                 %assigns the object s to serial port
set(s, 'InputBufferSize',256);      %number of bytes in input buffer
set(s, 'FlowControl', 'software');
set(s, 'BaudRate', 9600);
set(s, 'Parity', 'none');
set(s, 'DataBits', 8);
set(s, 'StopBit', 1);
set(s, 'Timeout', 10);
disp(get(s, 'Name'));               %displays the serial port name if connection is ok
b = 0;
fopen(s);                           %opens the serial port to start communication

%OCR RUN
for y = 1:10000                         %Number of time sample picture taken
img=snapshot(cam);                  %takes picture to process
%imshow(img)                         %preview the picture(not necessary)

results = ocr(img,roi,'CharacterSet','0123456789.','TextLayout','Block'); %Run ocr for all values except pm2.5
results.Words

results2 = ocr(img,roi2,'CharacterSet','0123456789.','TextLayout','Block'); %Run ocr for only pm2.5
results2.Words %show only output of pm2.5

cnt = size(results.Words,1)+size(results2.Words,1);        %IMPORTANT: count the number of row present in words array
y                                   %print the number of sample taken

if cnt ~= 6                         %check if ocr took photo containing exactly 11 words
        disp('Ignored')             %print ignored if word not equal to 11
        beep                        %produce beep sound
        img=snapshot(cam);          %take picture again to process        
        results = ocr(img,roi,'CharacterSet','0123456789.','TextLayout','Block');     %Run OCR again for all values except pm2.5
        results.Words
        results2 = ocr(img,roi2,'CharacterSet','0123456789.','TextLayout','Block'); %Run ocr for only pm2.5
        results2.Words
        
        cnt = size(results.Words,1)+size(results2.Words,1);%IMPORTANT: count the number of row present in words array
        pause(2);                   %delay 2 second
else                                %if word count = 11 then process the picture
        results.Text;                %print the values
        results2.Text;               %print only pm2.5
        %%From here labview code starts            

        numformat = str2double(results.Words); %convert to number
        numformat2 = str2double(results2.Words);    % convert to number
        labview(1,1) = numformat2(1,1);     %store the pm2.5 value in labview row 1 column 1
        
        if numformat(2,1) == 0 %IMPORTANT: if the value of TVOC or HCHO is zero the excel file shows no value
        labview(1,2) = 0.001;  %assign a value of 0.001 if the value is 0
        else
        labview(1,2) = numformat(1,1); %assign the originial value if the value is not 0
        end
        if numformat(3,1) == 0 %IMPORTANT: if the value of TVOC or HCHO is zero the excel file shows no value
        labview(1,3) = 0.001; %assign a value of 0.001 if the value is 0
        else
        labview(1,3) = numformat(2,1); %assign the originial value if the value is not 0
        end
        labview(1,4) = numformat(3,1); %store the temp value in labview row 3 column 1
        labview(1,5) = numformat(4,1); %store the hum value in labview row 4 column 1
        labview(1,6) = numformat(5,1); %store the CO2 value in labview row 5 column 1


         %a = fscanf(s); %reads data and store in a
         % m = str2double(labview);  %arrange numbers serially
          fprintf(s, num2str(labview));   %print values to serial port
          labview
          %m                         %print the values

        pause(2);                   %run whole loop every 1 second
end

end
fclose(s);                          %close the serial port (use it if you shut the program while running using ctr;+c) 
%%%%%%copy upto here%%%%%
