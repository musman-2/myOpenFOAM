/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2011 OpenFOAM Foundation
    Copyright (C) 2016 OpenCFD Ltd.
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

Global
    New variables in createFields.H

Description
    Added to createField.H

\*---------------------------------------------------------------------------*/
//
//
//Read force parameter file defined in constant folder
IOdictionary forceDict
(
        IOobject
        (
                "forceDict",
                runTime.constant(),
                mesh,
                IOobject::MUST_READ_IF_MODIFIED,
                IOobject::NO_WRITE
                )
);
//
//Read force calculation parameters again for power calculation from constant folder
IOdictionary powerDict
(
        IOobject
        (
                "powerDict",
                runTime.constant(),
                mesh,
                IOobject::MUST_READ_IF_MODIFIED,
                IOobject::NO_WRITE
                )
);
//
//Read fish propoerties from constant folder
IOdictionary propDict
(
        IOobject
        (
                "propertiesSolid",
                runTime.constant(),
                mesh,
                IOobject::MUST_READ_IF_MODIFIED,
                IOobject::NO_WRITE
                )
);
//

// Initial Condition of fish
IOdictionary initialDict
(
        IOobject
        (
                "initials",
                runTime.constant(),
                mesh,
                IOobject::MUST_READ_IF_MODIFIED,
                IOobject::AUTO_WRITE
                )
);

// Acceleration Source

        volVectorField accSource
        (
         IOobject
        (
        "accSource",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
        ),
        mesh,
        dimensionedVector("accSource", dimensionSet(0, 1, -2, 0, 0, 0, 0), vector(0, 0, 0))
);
//
volVectorField omegaZ
(
        IOobject
        (
                "omegaZ",
                runTime.timeName(),
                mesh,
                IOobject::NO_READ,
                IOobject::NO_WRITE
                ),
        mesh,
        dimensionedVector("omegaZ", dimensionSet(0, 0, -1, 0, 0, 0, 0), vector(0,0,0))
);
//
volVectorField omegaZDot
(
        IOobject
        (
                "omegaZDot",
                runTime.timeName(),
                mesh,
                IOobject::NO_READ,
                IOobject::NO_WRITE
                ),
        mesh,
        dimensionedVector("omegaZDot", dimensionSet(0, 0, -2, 0, 0, 0, 0), vector(0,0,0))
);

// For calculation of Inertial field vorticity
        volVectorField vortUinertial
        (
            IOobject
            (
                "vortUinertial",             // Name of the field
                runTime.timeName(),          // Current time directory
                mesh,                        // Mesh on which the field is defined
                IOobject::NO_READ,           // Do not read from file
                IOobject::AUTO_WRITE         // Automatically write at write times
            ),
        mesh,
        dimensionedVector("vortUinertial", dimensionSet(0, 0, -1, 0, 0, 0, 0), vector(0,0,0))

        );


//
//*********************************************************************** //
