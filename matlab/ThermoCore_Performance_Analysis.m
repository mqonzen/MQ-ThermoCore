
% MQ ThermoCore - Performance Analysis
% Mohammed Qadan
% December 28, 2026

clear;
clc;
close all;

% Experimental data
time = 0:15:120;

passive = [30 28.8 27.7 26.8 25.8 25.1 24.5 23.9 23.3];
active = [30 26.7 24.3 22.7 21.6 20.8 20.5 20.2 19.8];

ambient = 19;

% Calculate performance
passiveDrop = passive(1) - passive(end);
activeDrop = active(1) - active(end);

passiveRate = passiveDrop / 2;
activeRate = activeDrop / 2;

improvement = ((activeDrop - passiveDrop) / passiveDrop) * 100;

% Generate graph
figure('Color','white');

plot(time, passive, '-o', 'LineWidth', 2);
hold on;
plot(time, active, '-s', 'LineWidth', 2);

yline(ambient, '--k', 'Ambient Temperature');

grid on;
xlabel('Time (s)');
ylabel('Temperature (°C)');
title('MQ ThermoCore - Cooling Performance');

legend('Passive Cooling', 'Active Cooling', ...
    'Location', 'northeast');

xlim([0 120]);
ylim([18 31]);
xticks(0:15:120);

% Display results
fprintf('THERMOCORE PERFORMANCE RESULTS\n');
fprintf('Passive cooling: %.2f C/min\n', passiveRate);
fprintf('Active cooling: %.2f C/min\n', activeRate);
fprintf('Cooling improvement: %.2f%%\n', improvement);

% Export graph
set(gca, 'Color', 'white', ...
    'XColor', 'black', ...
    'YColor', 'black', ...
    'GridColor', [0.7 0.7 0.7], ...
    'FontSize', 12);

set(get(gca,'Title'), 'Color', 'black');
set(legend, 'Color', 'white', 'TextColor', 'black');
exportgraphics(gcf, 'ThermoCore_Cooling_Graph.png', ...
    'Resolution', 300);
