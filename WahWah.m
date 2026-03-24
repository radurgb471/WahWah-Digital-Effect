close all; clc; clear;

[x, Fs] = audioread("guitar2.wav");
x = x(:,1);
N = length(x);
t = (0:N-1)'/Fs;

fmin = 400;
fmax = 2200;
Q = 2.5;
mix = 0.9;
fwah = 3;  

fc = fmin + (fmax-fmin)*(0.5+0.5*sin(2*pi*fwah*t));

y = zeros(N,1);
w1 = 0; w2 = 0;

for n = 1:N

    omega = 2*pi*fc(n)/Fs;
    alpha = sin(omega)/(2*Q);

    b0 =  alpha;
    b1 =  0;
    b2 = -alpha;

    a0 =  1 + alpha;
    a1 = -2*cos(omega);
    a2 =  1 - alpha;

    b0 = b0/a0; b1 = b1/a0; b2 = b2/a0;
    a1 = a1/a0; a2 = a2/a0;

    v = x(n) - a1*w1 - a2*w2;
    yf = b0*v + b1*w1 + b2*w2;

    w2 = w1;
    w1 = v;

    y(n) = mix*yf + (1-mix)*x(n);
end

sound(y, Fs);

figure('Name', 'Analiza Auto-Wah', 'NumberTitle', 'off');

window = 1024;       
overlap = 512;       
nfft = 1024;         

subplot(2,1,1);
spectrogram(x, window, overlap, nfft, Fs, 'yaxis');
title('Spectrograma: Semnal Original (Intrare)');
colormap jet;

subplot(2,1,2);
spectrogram(y, window, overlap, nfft, Fs, 'yaxis');
title(['Spectrograma: Auto-Wah (LFO = ' num2str(fwah) ' Hz)']);
colormap jet;


