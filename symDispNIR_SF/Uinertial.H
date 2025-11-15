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
    Velocity in inertial ref frame.

Description
    Calculates velocity in inertial frame from velocity in non-inertial frame.

\*---------------------------------------------------------------------------*/

const vectorField& C_domain = mesh.C();
        forAll (Uinertial,ii)
        {
        Uinertial[ii] = U[ii] + (myVector.value() ^ C_domain[ii]);
        } 

//Calculate vorticity of Uinertial   
//vortUinertial = fvc::curl(Uinertial);
if (runTime.writeTime())
    {
	   vortUinertial = fvc::curl(Uinertial);
	 //  vortU = fvc::curl(U);
/*        volVectorField vortUinertial
        (
            IOobject
            (
                "vortUinertial",             // Name of the field
                runTime.timeName(),          // Current time directory
                mesh,                        // Mesh on which the field is defined
                IOobject::NO_READ,           // Do not read from file
                IOobject::AUTO_WRITE         // Automatically write at write times
            ),
            fvc::curl(Uinertial)             // Calculate the curl using fvc::curl()
        ); 

        // Optionally, output information to the terminal for verification
        Info << "Calculating and writing curl of Uinertial at time = " << runTime.timeName() << endl;
   */ }

//*********************************************************************** //
