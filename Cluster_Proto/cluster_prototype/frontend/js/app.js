// Cluster Prototype - Frontend Application
// Simulates the same instrument cluster logic as the C++ backend

class InstrumentCluster {
    constructor() {
        this.speed = 0;
        this.rpm = 0;
        this.fuel = 75;
        this.temp = 80;

        this.elements = {
            speed:    document.getElementById('speed-value'),
            rpm:      document.getElementById('rpm-value'),
            fuel:     document.getElementById('fuel-value'),
            fuelFill: document.getElementById('fuel-fill'),
            temp:     document.getElementById('temp-value'),
            warnings: document.getElementById('warnings'),
            seatbelt: document.getElementById('tt-seatbelt'),
            engine:   document.getElementById('tt-engine'),
            fuelTT:   document.getElementById('tt-fuel'),
            tempTT:   document.getElementById('tt-temp'),
            handbrake:document.getElementById('tt-handbrake'),
        };
    }

    start() {
        this.updateDisplay();
        setInterval(() => this.simulateCycle(), 1000);
    }

    simulateCycle() {
        // Simulate CAN message values
        this.speed = Math.floor(Math.random() * 240);
        this.rpm   = Math.floor(Math.random() * 8000);
        this.fuel  = Math.max(0, Math.min(100, this.fuel + (Math.random() > 0.5 ? -1 : 0)));
        this.temp  = 60 + Math.floor(Math.random() * 60);

        this.updateDisplay();
    }

    updateDisplay() {
        // Gauges
        this.elements.speed.textContent = this.speed;
        this.elements.rpm.textContent   = this.rpm;
        this.elements.fuel.textContent  = this.fuel + '%';
        this.elements.fuelFill.style.width = this.fuel + '%';
        this.elements.temp.textContent  = this.temp;

        // Color speed based on value
        if (this.speed > 180) {
            this.elements.speed.style.color = '#ff4444';
        } else if (this.speed > 120) {
            this.elements.speed.style.color = '#ffaa00';
        } else {
            this.elements.speed.style.color = '#00ff88';
        }

        // Color RPM
        if (this.rpm > 7000) {
            this.elements.rpm.style.color = '#ff4444';
        } else if (this.rpm > 6000) {
            this.elements.rpm.style.color = '#ffaa00';
        } else {
            this.elements.rpm.style.color = '#00ff88';
        }

        this.updateTelltales();
        this.updateWarnings();
    }

    updateTelltales() {
        // Low fuel
        this.setTelltale(this.elements.fuelTT,
            this.fuel < 15 ? 'active' : (this.fuel < 25 ? 'warning' : ''));

        // High temp
        this.setTelltale(this.elements.tempTT,
            this.temp > 110 ? 'blink' : (this.temp > 95 ? 'active' : ''));

        // Engine check (high RPM)
        this.setTelltale(this.elements.engine,
            this.rpm > 7000 ? 'blink' : (this.rpm > 6000 ? 'warning' : ''));
    }

    setTelltale(element, className) {
        element.classList.remove('active', 'warning', 'blink');
        if (className) {
            element.classList.add(className);
        }
    }

    updateWarnings() {
        const warnings = [];

        if (this.fuel < 10) {
            warnings.push({ msg: 'Fuel level critically low!', level: 'critical' });
        } else if (this.fuel < 25) {
            warnings.push({ msg: 'Low fuel warning', level: 'warn' });
        }

        if (this.temp > 110) {
            warnings.push({ msg: 'Engine overheating!', level: 'critical' });
        } else if (this.temp > 95) {
            warnings.push({ msg: 'High engine temperature', level: 'warn' });
        }

        if (this.rpm > 7000) {
            warnings.push({ msg: 'RPM in redline zone!', level: 'critical' });
        } else if (this.rpm > 6000) {
            warnings.push({ msg: 'High RPM warning', level: 'warn' });
        }

        this.elements.warnings.innerHTML = warnings
            .map(w => `<div class="warning-item ${w.level}">${w.msg}</div>`)
            .join('');
    }
}

document.addEventListener('DOMContentLoaded', () => {
    const cluster = new InstrumentCluster();
    cluster.start();
});
