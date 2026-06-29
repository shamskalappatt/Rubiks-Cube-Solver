export default function createSolvedCube() {
    const cubies = [];

    let id = 0;

    for (let x = -1; x <= 1; x++) {
        for (let y = -1; y <= 1; y++) {
            for (let z = -1; z <= 1; z++) {

                if (x === 0 && y === 0 && z === 0)
                    continue;

                const colors = {};

                if (x === 1) colors.R = "red";
                if (x === -1) colors.L = "orange";

                if (y === 1) colors.U = "white";
                if (y === -1) colors.D = "yellow";

                if (z === 1) colors.F = "green";
                if (z === -1) colors.B = "blue";

                cubies.push({
                    id: id++,
                    position: [x, y, z],
                    colors
                });
            }
        }
    }

    return cubies;
}