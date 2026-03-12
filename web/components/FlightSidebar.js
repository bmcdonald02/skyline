const FlightSidebar = {
    name: 'FlightSidebar',
    props: {
        flights: Array,
        selected: String,
        loading: Boolean
    },
    emits: ['select'],
    template: `
        <aside>
            <div class="sidebar-header">
                <span class="sidebar-title">Flights</span>
                <span class="sidebar-count">{{ flights.length }}</span>
            </div>

            <div class="sidebar-search">
                <input
                    v-model="query"
                    placeholder="Search callsign..."
                    spellcheck="false"
                />
            </div>

            <div class="flight-list">
                <div
                    v-if="loading"
                    class="sidebar-empty"
                >
                    Loading...
                </div>

                <div
                    v-else-if="filtered.length === 0"
                    class="sidebar-empty"
                >
                    No results
                </div>

                <div
                    v-for="flight in filtered"
                    :key="flight.callsign"
                    :class="['flight-item', { active: flight.callsign === selected }]"
                    @click="$emit('select', flight.callsign === selected ? null : flight.callsign)"
                >
                    <div class="flight-call">{{ flight.callsign || 'UNKNOWN' }}</div>
                    <div class="flight-meta">
                        <span>{{ flight.ground_speed_kts?.toFixed(0) }} kts</span>
                        <span>{{ flight.altitude_ft?.toFixed(0) }} ft</span>
                    </div>
                </div>
            </div>
        </aside>
    `,
    data() {
        return { query: '' }
    },
    computed: {
        filtered() {
            if (!this.query) return this.flights
            const q = this.query.toLowerCase()
            return this.flights.filter(f =>
                f.callsign?.toLowerCase().includes(q)
            )
        }
    }
}

const sidebarStyle = document.createElement('style')
sidebarStyle.textContent = `
    aside {
        width: 240px;
        flex-shrink: 0;
        background: var(--surface);
        border-left: 1px solid var(--border);
        display: flex;
        flex-direction: column;
        overflow: hidden;
    }

    .sidebar-header {
        display: flex;
        align-items: center;
        justify-content: space-between;
        padding: 14px 16px 10px;
        border-bottom: 1px solid var(--border);
    }

    .sidebar-title {
        font-family: var(--mono);
        font-size: 11px;
        letter-spacing: 0.12em;
        color: var(--subtext);
        text-transform: uppercase;
    }

    .sidebar-count {
        font-family: var(--mono);
        font-size: 11px;
        color: var(--accent);
    }

    .sidebar-search {
        padding: 10px 12px;
        border-bottom: 1px solid var(--border);
    }

    .sidebar-search input {
        width: 100%;
        background: var(--bg);
        border: 1px solid var(--border);
        border-radius: 4px;
        padding: 6px 10px;
        font-family: var(--mono);
        font-size: 11px;
        color: var(--text);
        outline: none;
        transition: border-color 0.15s;
    }

    .sidebar-search input:focus {
        border-color: var(--accent);
    }

    .sidebar-search input::placeholder {
        color: var(--muted);
    }

    .flight-list {
        flex: 1;
        overflow-y: auto;
        scrollbar-width: thin;
        scrollbar-color: var(--muted) transparent;
    }

    .sidebar-empty {
        padding: 24px 16px;
        font-size: 12px;
        color: var(--subtext);
        text-align: center;
    }

    .flight-item {
        padding: 10px 16px;
        border-bottom: 1px solid var(--border);
        cursor: pointer;
        transition: background 0.1s;
    }

    .flight-item:hover {
        background: rgba(56, 189, 248, 0.04);
    }

    .flight-item.active {
        background: rgba(56, 189, 248, 0.08);
        border-left: 2px solid var(--accent);
    }

    .flight-call {
        font-family: var(--mono);
        font-size: 12px;
        color: var(--text);
        margin-bottom: 3px;
    }

    .flight-meta {
        display: flex;
        gap: 10px;
        font-size: 11px;
        color: var(--subtext);
    }
`
document.head.appendChild(sidebarStyle)
